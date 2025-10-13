//
// Created by vuk on 10/8/25.
//
#include "symbol.h"

#include <stdexcept>

#include "utilities.h"


symbol &symbol::getSymbol() {
    static symbol sym;
    return sym;
}
void symbol::setName(const char * name) {
    this->name = name;
}
void symbol::setTypeName(const char *name) {
    this->type = name;
}

void symbol::setSize(uint64_t size) {
    this->size = size;
}

void symbol::setOffset(uint64_t offset) {
    this->offset = offset;
}
void symbol::setBaseTypeTrue()  {
    base_type = true;
}
void symbol::setGlobalVariableFoundTrue() {
    global_variable_found = true;
}


uint64_t symbol::getSize() const {
    return size;
}

uint64_t symbol::getOffset() const {
    return offset;
}
const std::string &symbol::getName() const {
    return name;
}


void symbol::perform_type_check() const {
    if (const unsigned long typeName_len = type.size(); !base_type || type[typeName_len-3] !='i' ||type[typeName_len-2] !='n' || type[typeName_len-1] !='t' )
        throw std::runtime_error("Only integer types allowed.");


    if (size != 8ul && size != 4ul)
        throw std::runtime_error("The specified integer variable must be either 4 or 8 bytes long");
}

bool symbol::isglobalVariableFound() const {
    return global_variable_found;
}



