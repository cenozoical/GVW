//
// Created by vuk on 9/26/25.
//
#include "utilities.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>
#include <elf.h>
#include <cstdio>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <fstream>



using namespace std;


/*
 splits string into no-zero tokens separated by delimiter
 */

static std::vector<std::string> splitString(const std::string& str, const std::string& delimiter) {
    std::vector<std::string> tokens;
    size_t start = 0;
    size_t end = str.find(delimiter);

    while (end != std::string::npos) {
        if (end != start)
            tokens.push_back(str.substr(start, end - start));
        start = end + delimiter.length();
        end = str.find(delimiter, start);
    }
    // Add the last token
    if (start!=str.size())
        tokens.push_back(str.substr(start, end));

    return tokens;
}


/*
 for a given process ID and the program name, returns the "live" (wherever ASlR has mapped it) native sections base address.
 Since the gcc 9.4.0 on Ubuntu 20.04 maps programs "native" sections together (.data, .text, .bss) -
 regardless whether executable is position independent or not (compiled with -fPIE and -pie flags),
 there is no need to check whether executable is PIE or not
 */

uint64_t utilities::getBaseAddress(pid_t pid, const char * programName) {
    ifstream input (string("/proc/").append(to_string(pid)).append(string("/maps")));
    if (!input.is_open())throw runtime_error("error opening /proc/pid/maps file");

    string targetLine;
     while (getline(input, targetLine)) {
         vector<string> tokens = splitString(targetLine, " ");
         if (strcmp(programName, utilities::getNameFromPath(tokens.back().c_str())) != 0) continue;

         string baseAddress_s = splitString(tokens[0], "-")[0];
         return stoull(baseAddress_s, nullptr, 16);
     }
     throw runtime_error(string(programName).append(string(" section not found")));

}
/*
e.g. for a "/user/programs/test.c input", it returns test.c
 */
const char * utilities::getNameFromPath(const char *path)
{
    const char * last_slash, *iterator;
    last_slash = iterator = path;
    while (*iterator != '\0')
    {
    if (*iterator == '/') last_slash = iterator;
    iterator++;
    }
    return *last_slash == '/' ? last_slash + 1 : last_slash;

}

/*
Interprets command line arguments of a tracer program
 */
utilities::argv_info utilities::getSymbolAndTracee(int argc, const char * argv[]) {
    argv_info ainfo;

    ainfo.tracee_path = ainfo.symbol_name = ainfo.tracee = nullptr;
    ainfo.tracee_args = nullptr;

    int tracee_arg_begin, trace_arg_end;//indexes of [begin, end) of the tracee program arguments
    tracee_arg_begin = trace_arg_end = -1;

    for(int i = 1; i < argc; i++)
        if (strcmp(argv[i], "--var") == 0) {
            if (tracee_arg_begin != -1)
                trace_arg_end = i;
            ainfo.symbol_name = argv[i+1];
            i++; //avoids interpreting " --var --exec  path" as a legitimate argument
        }
        else if (strcmp(argv[i], "--exec") == 0)
        {
            ainfo.tracee_path = argv[i +1];
            tracee_arg_begin = i+2;
            i++;//avoids interpreting "--exec --var x" as a legitimate argument
        }
    if (trace_arg_end == -1) trace_arg_end = argc;

    if (ainfo.tracee_path == nullptr) throw runtime_error("Tracee path not specified");
    if (ainfo.symbol_name == nullptr) throw runtime_error("Variable name not specified");
    ainfo.tracee = getNameFromPath(ainfo.tracee_path);

    if (argv[tracee_arg_begin] != nullptr) {
        ainfo.tracee_args = new char * [trace_arg_end - tracee_arg_begin +1 ];
        for (int i = tracee_arg_begin, j = 0; i <trace_arg_end; i++, j++)
            ainfo.tracee_args[j] = const_cast<char *>(argv[i]);
        ainfo.tracee_args[trace_arg_end - tracee_arg_begin] = nullptr;
    }

    return ainfo;



}






