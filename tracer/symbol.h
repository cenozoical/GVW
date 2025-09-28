//
// Created by vuk on 9/26/25.
//

#ifndef TRACER_SYMBOL_H
#define TRACER_SYMBOL_H
#include <cstdint>

struct  symbol {
    bool isObject;
    uint64_t offset;
    int size;

};
#endif //TRACER_SYMBOL_H