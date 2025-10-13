//
// Created by vuk on 9/27/25.
//
#include "tracer.h"

#include <sys/ptrace.h>
#include <elf.h>
#include <cstdio>


#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

#include <pthread.h>
#include <thread>
#include "x86_64_debug_manager.h"
#include "symbol.h"
#include "variable_manager.h"
using namespace std;




void  process_tracee_signals() {
    while (true) {
        int status;
        pid_t pid = waitpid(-1, &status, 0);//waits for status change in any of the child's threads
        if (WIFSTOPPED(status)) //tracee thread was stopped by a signal
        {
                int event = status >> 16;

                if (event == 0)
                {
                        if (WSTOPSIG(status) == SIGTRAP) //breakpoint has been hit
                        {
                            char op = x86_64_debug_manager::getManager().processDebugStatusRegister(pid);
                            if (op == 'r') // the breakpoint is from the hardware
                            {
                                const uint64_t value = variable_manager::getVariableManager().getLastValueRead();
                                /*
                                 "\x1b[0;36m makes terminal letters cyan.
                                "\x1b[0m resets terminal color to default.
                                printing flush guarantees that tracers output will be printed before resuming tracee,
                                and therefore no output interleaving should happen.
                                 */
                                cout << "\x1b[0;36m" << symbol::getSymbol().getName() << " read "  << value << "\x1b[0m" << endl << flush;

                            }
                            else if (op == 'w') {
                                const uint64_t prev_value = variable_manager::getVariableManager().getLastValueRead();
                                const uint64_t value = variable_manager::getVariableManager().readValueFromTracee(pid);
                                cout << "\x1b[0;36m" << symbol::getSymbol().getName() << " write " << prev_value << " -> " << value  << "\x1b[0m" << endl << flush;
                            }
                        }
                        else
                        {

                            /*
                            This is the signal sent from the newly created tracee threads after the parents process
                            is being resumed.
                             */

                            // making sure that the new tracee threads reports all the newly created threads
                            if (ptrace(PTRACE_SETOPTIONS, pid, 0, PTRACE_O_TRACECLONE) == -1)
                                throw std::runtime_error("ptrace(PTRACE_SETOPTIONS)");
                            x86_64_debug_manager::getManager().configureTraceeThread(pid);
                        }
                }
                /*
                whether it was a SIGTRAP, SIGSTOP or PT event signal e.g. PT_CLONE_EVENT, the tracee thread is resumed
                after the signal is being processed
                 */
                if (ptrace(PTRACE_CONT, pid, NULL, NULL)==-1)throw runtime_error("CONT event");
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
