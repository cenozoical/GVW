//
// Created by vuk on 9/26/25.
//

#ifndef TRACER_SYMBOL_H
#define TRACER_SYMBOL_H
#include <cstdint>
#include <string>
class  symbol {
    std::string name, type;
    uint64_t offset;
    uint64_t size;
    bool base_type = false;
    bool global_variable_found = false;

    symbol() = default;

public:

    static symbol & getSymbol();

    symbol(const symbol&) = delete;
    symbol& operator=(const symbol&) = delete;
    symbol(symbol&&) = delete;
    symbol& operator=(symbol&&) = delete;

    void setName(const char * name);
    void setTypeName(const char * name);
    void setSize(uint64_t size);
    void setOffset(uint64_t offset);
    void setBaseTypeTrue();
    void setGlobalVariableFoundTrue();


    uint64_t getSize() const;
    uint64_t getOffset() const;
    void perform_type_check() const noexcept(false);
    bool isglobalVariableFound() const;
    const std::string & getName() const;

};
#endif //TRACER_SYMBOL_H