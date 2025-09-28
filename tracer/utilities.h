//
// Created by vuk on 9/26/25.
//

#ifndef TRACER_UTILITIES_H
#define TRACER_UTILITIES_H
#include <string>
#include <vector>
#include  "symbol.h"
std::string exec_command(const char* cmd);//executes a shell command and returns its output
std::vector<std::string> splitString(const std::string& s, char delimiter); //splits string into non-zero sized tokens

bool symbol_info(const char * dwarf_path, const char * symbol_name, symbol &sym);
uint64_t getBaseAddress (pid_t pid, const char * programName);

const char * getNameFromPath(const char *path);
#endif //TRACER_UTILITIES_H