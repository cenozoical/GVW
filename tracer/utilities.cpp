//
// Created by vuk on 9/26/25.
//
#include "utilities.h"
#include <iostream>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <string>
#include <array>
#include <vector>
#include <sstream>


using namespace std;
std::string exec_command(const char* cmd) {
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}
std::vector<std::string> splitString(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s); // Create a stringstream from the input string

    while (std::getline(tokenStream, token, delimiter)) { // Extract tokens using getline
        if (token.size() != 0)tokens.push_back(token);
    }
    return tokens;
}

bool symbol_info(const char * dwarf_path, const char * symbol_name, symbol &sym) {

    string command = "readelf -s "  + string(dwarf_path)+  " | grep \" " + string(symbol_name) + "$\"";


    string symbol_info =  exec_command(command.c_str());
    if (symbol_info.size() == 0) return false;
    vector <string> tokens = splitString(symbol_info, ' ');
    string offset_s = tokens[1];
    string size_s = tokens[2];
    string type_s = tokens[3];

    sym.offset = stoull(offset_s, nullptr, 16);
    sym.size = stoi(size_s);
    sym.isObject = type_s == "OBJECT";

    return true;
}

uint64_t getBaseAddress(pid_t pid, const char * programName) {
    string command = "pmap " + to_string(pid) +  string(" | grep ' ") + string(programName)+"$' ";
    stringstream sections_info = stringstream(exec_command(command.c_str()));
    string first_section, base_address_s;
    getline(sections_info, first_section, '\n');
    base_address_s = splitString(first_section, ' ')[0];

    return stoull(base_address_s, nullptr, 16);

}

const char * getNameFromPath(const char *path)
{
    const char * last_slash, *iterator;
    last_slash = iterator = path;
    while (*iterator != NULL)
    {
    if (*iterator == '/') last_slash = iterator;
    iterator++;
    }
    return *last_slash == '/' ? last_slash + 1 : last_slash;

}




