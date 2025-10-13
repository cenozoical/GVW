//
// Created by vuk on 10/6/25.
//

#ifndef TRACER_DWARF_PROCESSOR_H
#define TRACER_DWARF_PROCESSOR_H

#include  "symbol.h"
#include <libdwarf/libdwarf.h>
class dwarf_processor {
    Dwarf_Debug dbg;
    Dwarf_Half cu_address_size; //address size in a currently traversed compilation unit
    void processCompilationUnits();
    bool visitCompilationUnit(Dwarf_Die &cu_die);
    bool isTargetVariableDefinition(Dwarf_Die &global_die);

    dwarf_processor () = default;
public:
    static dwarf_processor & getDwarfProcessor();

    dwarf_processor(const dwarf_processor&) = delete;
    dwarf_processor& operator=(const dwarf_processor&) = delete;
    dwarf_processor(dwarf_processor&&) = delete;
    dwarf_processor& operator=(dwarf_processor&&) = delete;

    void getSymbolInfo(const char * dwarf_path);
};


#endif //TRACER_DWARF_PROCESSOR_H