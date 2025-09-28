#include <sys/ptrace.h>
#include <sys/uio.h>
#include <elf.h>
#include <stdio.h>
#include <iostream>
#include <cstdio>
#include <memory>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <thread>
#include <string.h>
#include "utilities.h"
#include "symbol.h"
#include "tracer.h"

using namespace std;

uint64_t address;
/*
address - address of a global variable that is to be traced.
The address itself is determined by its offset from the ELF header, as well
as the ASLR mapping of the sections read from the proc/pid/maps file (-pmap command)
 */
 uint64_t d7;
 /*
d7 variable holds the value of the X86_64 debug control register.
  */
pid_t child;
int data_size;
/*
data_size - size of the global variable that is to be traced.
ptrace interface only allows for reading 64 bit values from the tracee memory, so this variable
is there to dictate how the value read is to be interpreted
 */

int main(int argc, char* const* argv) {
    const char * tracee_path, *symbol_name, *tracee;
    int first_argument ;
    {
        tracee_path = symbol_name = tracee = nullptr;
        first_argument = 0;
        for(int i = 1; i < argc; i++)
            if (strcmp(argv[i], "--var") == 0)
                symbol_name = argv[i+1];
            else if (strcmp(argv[i], "--exec") == 0)
            {
               tracee_path = argv[i +1];
               first_argument = i+2;
            }
        if (tracee_path == nullptr)
        {
            cerr << "Tracee path not specified" << '\n';
            exit(9);
        }
        else if (symbol_name == nullptr)
        {
            cerr << "Symbol name not specified" << '\n';
            exit(9);
        }
        tracee = getNameFromPath(tracee_path);
    }
    symbol sym;
    if (!symbol_info(tracee_path, symbol_name, sym)){
        cerr << "Symbol not defined!";
        exit(9);
    }

    data_size = sym.size;

    /*
    The next block sets the x86_64 debug control register according to https://pdos.csail.mit.edu/6.828/2004/readings/i386/s12_02.htm
    Whenever DR0 address is being written to or read from, it will cause a hardware breakpoint.
    Whenever DR1 address is being written to, it will cause a hardware breakpoint.
    THe idea is to write the target address inside both DR0 and DR1 registers and later infer the event from the D6 status register.
     */
    {
        d7 = 0;
        d7 |= 0x00130005;
        if (sym.size == 2) d7 |= 0x00440000;
        else if (sym.size == 4) d7 |= 0x00CC0000;
        else if (sym.size == 8) d7 |= 0x00880000;
    }

    child = fork();
    if(child == 0) {
        /*
        the next block separates childs standard output from its parents, so that it doesn't cause interference.
         */
        {
             int dev_null_fd = open("/dev/null", O_WRONLY);
             if (dev_null_fd < 0) {
                 perror("open /dev/null");
                 _exit(1); // Use _exit in child after fork
             }

             // Redirect stdout (file descriptor 1) to /dev/null
             if (dup2(dev_null_fd, STDOUT_FILENO) == -1) {
                 perror("dup2 stdout");
                 _exit(1);
             }

             close(dev_null_fd);
        }


        ptrace(PTRACE_TRACEME, 0, NULL, NULL);
        execv(tracee_path, argv+first_argument);
    }
    else {
        int status;
        waitpid(child, &status, 0);
        uint64_t base_address = getBaseAddress(child, tracee);
        address = base_address + sym.offset;
        tracer();



    }

}