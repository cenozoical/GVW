//
// Created by vuk on 10/4/25.
//

#include "variable_manager.h"
#include <pthread.h>
#include <thread>
#include <cerrno>

#include <sys/ptrace.h>
#include <elf.h>
#include <stdio.h>



#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <iostream>

#include "symbol.h"

using namespace std;

variable_manager &variable_manager::getVariableManager() {
    static variable_manager vm;
    return vm;
}




void variable_manager::setupManager(uint64_t aslr_base_address) {
    uint64_t size = symbol::getSymbol().getSize();
    shift_count = (8ul -size) * 8;
    this->address = aslr_base_address + symbol::getSymbol().getOffset();

}
uint64_t variable_manager::readValueFromTracee(pid_t pid) {

    errno = 0;
    value = ptrace(PTRACE_PEEKDATA, pid, address, NULL);
    if (errno !=0)  throw runtime_error("ptrace(PEEKDATA) register ");
    value <<= shift_count;
    value >>= shift_count;
    return value;
}

uint64_t variable_manager::getLastValueRead() const {
    return value;
}
uint64_t variable_manager::getAddress() const {
    return address;
}


