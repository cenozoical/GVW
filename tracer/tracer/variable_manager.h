//
// Created by vuk on 10/4/25.
//

#ifndef TRACER_VARIABLE_MANAGER_H
#define TRACER_VARIABLE_MANAGER_H
#include <cstdint>
#include <sys/types.h>


class variable_manager {
    uint64_t value, address;
    /*
     PTRACE_PEEKDATA reads 64-bit values only
     The field shift_count is kept as a key for interpreting the right value:
     value = (value_read << shift_count) >> shift_count; Its value depends on the watched variable size.
     */
    int shift_count;

    variable_manager() = default;
public:

    static variable_manager & getVariableManager();

    variable_manager(const variable_manager&) = delete;
    variable_manager& operator=(const variable_manager&) = delete;
    variable_manager(variable_manager&&) = delete;
    variable_manager& operator=(variable_manager&&) = delete;

    void setupManager(uint64_t aslr_base_address);
    uint64_t readValueFromTracee(pid_t pid);
    uint64_t getLastValueRead() const;
    uint64_t getAddress() const;
};


#endif //TRACER_VARIABLE_MANAGER_H