//
// Created by vuk on 9/30/25.
//
#include "x86_64_debug_manager.h"
#include "symbol.h"
#include <sys/ptrace.h>
#include <elf.h>
#include <sys/user.h>
#include <stdio.h>


#include <cerrno>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

#include <pthread.h>
#include <thread>

#include "variable_manager.h"
using namespace std;
#define DR_OFFSET(x) (offsetof(struct user, u_debugreg[x]))



// Code in this file is written with respect to https://pdos.csail.mit.edu/6.828/2004/readings/i386/s12_02.htm


x86_64_debug_manager & x86_64_debug_manager::getManager() {
static x86_64_debug_manager manager;
    return manager;
}



/*
  The following function sets the x86_64 debug control register according to https://pdos.csail.mit.edu/6.828/2004/readings/i386/s12_02.htm
  Whenever DR0 address is being written to or read from, it will cause a hardware breakpoint.
  Whenever DR1 address is being written to, it will cause a hardware breakpoint.
  THe idea is to write the target address inside both DR0 and DR1 registers and later infer the event from the D6 status register.
   */
void x86_64_debug_manager::calculateDebugControlRegister() {
    d7 = 0;
  d7 |= 0x00130005;
    const uint64_t size = symbol::getSymbol().getSize();
  if (size == 2) d7 |= 0x00440000;
  else if (size == 4) d7 |= 0x00CC0000;
  else if (size == 8) d7 |= 0x00880000;
}

/*
 For a given pid, the following function checks its x86_64 debug status register (D6) and resets is bits to zero,
 as its bits aren't cleared on register read.
 It returns:
 'r' if read operation has caused a hardware breakpoint
 'w' if write operation has caused a hardware breakpoint
 0 if no hardware breakpoint has occurred
 */
char x86_64_debug_manager::processDebugStatusRegister(pid_t pid) const{
    uint64_t d6 = 0;
    errno = 0;
    d6 = ptrace(PTRACE_PEEKUSER, pid, (void*)DR_OFFSET(6), NULL);
    if (errno!=0) throw runtime_error("ptrace(PEEKUSER) dr6 register ");
    char op = 0;
    if ((d6 & 0b11) == 0b11)
        op = 'w';//write
    else if ((d6 & 0b01) == 0b01)
        op = 'r';

    d6 = 0;
    if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(6), d6) == -1)
        throw runtime_error("ptrace(POKEUSER) dr6 register ");
    return op;
}
/*
 The following function sets up the tracee process thread with respect to its debug register context.
 */
void x86_64_debug_manager::configureTraceeThread( pid_t pid) const {


    const uint64_t address = variable_manager::getVariableManager().getAddress();
    //setting d0, d1 and d7 x86_64 debug registers.
    if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(0), address) == -1)
        throw std::runtime_error("ptrace(POKEUSER) dr0 register");

    if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(1), address) == -1)
        throw std::runtime_error("ptrace(POKEUSER) dr1 register");

    if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(7), d7) == -1)
        throw std::runtime_error("ptrace(POKEUSER) dr7 register");


}