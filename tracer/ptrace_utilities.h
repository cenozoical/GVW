//
// Created by vuk on 9/27/25.
//

#ifndef TRACER_PTRACE_UTILITIES_H
#define TRACER_PTRACE_UTILITIES_H
#include <cstdint>
#include <sys/types.h>

void configureTraceeThread( pid_t child, uint64_t d7, uint64_t address);
#endif //TRACER_PTRACE_UTILITIES_H