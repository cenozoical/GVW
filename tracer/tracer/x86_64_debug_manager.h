//
// Created by vuk on 9/30/25.
//

#ifndef TRACER_X86_64_UTILITY_H
#define TRACER_X86_64_UTILITY_H
#include <cstdint>
#include <sys/types.h>
class x86_64_debug_manager {
    /*
    d7 field holds the value of the X86_64 debug control register.
    */
    uint64_t d7;
    x86_64_debug_manager() = default;
public:
    static x86_64_debug_manager & getManager();

    x86_64_debug_manager(const x86_64_debug_manager&) = delete;
    x86_64_debug_manager& operator=(const x86_64_debug_manager&) = delete;
    x86_64_debug_manager(x86_64_debug_manager&&) = delete;
    x86_64_debug_manager& operator=(x86_64_debug_manager&&) = delete;

    void configureTraceeThread( pid_t pid) const;
    void calculateDebugControlRegister();
    char processDebugStatusRegister(pid_t pid) const;
};


#endif //TRACER_X86_64_UTILITY_H