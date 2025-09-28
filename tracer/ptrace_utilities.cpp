//
// Created by vuk on 9/27/25.
//
#include <sys/user.h>
#include <unistd.h>
#include <pthread.h>
#include <thread>
#include <sys/ptrace.h>
#include <sys/uio.h>
#include <elf.h>
#include <stdio.h>
#define DR_OFFSET(x) (offsetof(struct user, u_debugreg[x]))


void configureTraceeThread( pid_t pid, uint64_t d7, uint64_t address) {



    // making sure that the new tracee threads reports all the newly created threads
    if (ptrace(PTRACE_SETOPTIONS, pid, 0, PTRACE_O_TRACECLONE) == -1) {
        perror("ptrace(PTRACE_SETOPTIONS)");
        exit(1);
    }


    //setting d0, d1 and d7 x86_64 debug registers.
    if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(0), address) == -1) {
        perror("ptrace(POKEUSER) dr0 register");
        exit(1);
    }

    if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(1), address) == -1) {
        perror("ptrace(POKEUSER) dr1 register");
        exit(1);
    }

    if (ptrace(PTRACE_POKEUSER, pid, (void*)DR_OFFSET(7), d7) == -1) {
        perror("ptrace(POKEUSER) dr7 register");
        exit(1);
    }


}

