//
// Created by vuk on 9/27/25.
//
#include "tracer.h"

#include <sys/ptrace.h>
#include <elf.h>
#include <stdio.h>


#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/user.h>
#include <pthread.h>
#include <thread>
#include "ptrace_utilities.h"
#define DR_OFFSET(x) (offsetof(struct user, u_debugreg[x]))

#include "utilities.h"
#include "symbol.h"
using namespace std;

extern uint64_t address, d7;
extern pid_t child;
extern int data_size;
void  tracer() {


    configureTraceeThread(child, d7, address);
    ptrace(PTRACE_CONT, child, NULL, NULL);

    while (true) {
        int status;
        pid_t pid = waitpid(-1, &status, 0);//waits for status change of any of the childs threads
        if (WIFSTOPPED(status)) //tracee thread was stopped by a signal
        {
                int event = status >> 16;

                if (event == 0)
                {
                        if (WSTOPSIG(status) == SIGTRAP) //breakpoint has been hit
                        {
                            /*
                            In here, using the x86_64 debug status register, it is checked whether there
                            was a hardware breakpoint and its causes.
                             */
                            uint64_t d6 = 0;
                            if ((d6 = ptrace(PTRACE_PEEKUSER, pid, (void*)DR_OFFSET(6), NULL)) == -1)
                            {
                                perror("ptrace(PEEKUSER) dr6 register ");
                                exit(1);
                            }
                            uint64_t data;
                            string msg = "";
                            if ((d6 & 0b11) == 0b11)
                                msg += "Write operation: ";
                            else if ((d6 & 0b01) == 0b01)
                                msg += "Read operation: ";
                            d6 = 0;
                            if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(6), d6) == -1)
                            {
                                perror("ptrace(POKEUSER) dr6 register ");
                                exit(1);
                            }
                            if (msg.size()!= 0) // the breakpoint is from the hadware
                            {
                                /*
                                PTRACE_PEEKDATA reads 64 bit values which are interpreted according to the size
                                of the variable being read.
                                 */
                                if ((data = ptrace(PTRACE_PEEKDATA, pid, address, NULL) )== -1)
                                {
                                    perror("ptrace(PEEKUSER) dr6 register ");
                                    exit(1);
                                }
                                int shift_count = (8 -data_size) * 8;
                                data <<= shift_count;
                                data >>= shift_count;
                                msg += to_string(data) + "\n";
                                cout << msg;
                            }
                        }
                        else
                        {

                            /*
                            This is the signal sent from the newly created tracee threads after the parents process
                            is being resumed.
                             */
                            configureTraceeThread(pid, d7, address);
                        }
                }
                /*
                whether it was a SIGTRAP, SIGSTOP or PT event signal e.g. PT_CLONE_EVENT, the tracee thread is resumed
                after signal is being processed
                 */
                ptrace(PTRACE_CONT, pid, NULL, NULL);
        }


        else if (WIFEXITED(status)) {
                // printf("Process %d exited with status %d\n", pid, WEXITSTATUS(status));
                break;
            }
        else if (WIFSIGNALED(status))
        {
                // printf("Process %d terminated by signal %d\n", pid, WTERMSIG(status));
                break;
        }

   }
}
