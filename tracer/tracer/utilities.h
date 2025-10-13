//
// Created by vuk on 9/26/25.
//

#ifndef TRACER_UTILITIES_H
#define TRACER_UTILITIES_H
#include <string>
#include <vector>
#include  "symbol.h"
namespace   utilities {

    uint64_t getBaseAddress (pid_t pid, const char * programName);

    const char * getNameFromPath(const char *path);

    struct argv_info {
        const char * tracee_path, *symbol_name, *tracee;
        char * * tracee_args;
    };


    argv_info getSymbolAndTracee(int argc, const char * argv[]) ;
}

#endif //TRACER_UTILITIES_H