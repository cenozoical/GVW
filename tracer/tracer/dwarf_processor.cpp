//
// Created by vuk on 10/6/25.
//

#include "dwarf_processor.h"

#include <cstring>
#include <sys/types.h> /* For open() */
#include <sys/stat.h>  /* For open() */
#include <fcntl.h>     /* For open() */
#include <iostream>
#include <stdlib.h>     /* For exit() */
#include <unistd.h>     /* For close() */
#include <stdexcept>


#include <libdwarf/libdwarf.h>
#include <libdwarf/dwarf.h>

/*
 Dwarf files are organized in a tree-like structure consisting of nodes, where each node is a DIE (debug information entry).
 A tree-like structure can have multiple roots, where root level entries refer to the compilation unit (CU) that comprise a DWARF file.
 Children of a CU die refer to global symbols. Note that a global variable inside a namespace is a second level below CU die.
 Static variable of an inner class is on a third level below CU die... This program only deals with first level global symbols.
 */

dwarf_processor& dwarf_processor::getDwarfProcessor() {
    static dwarf_processor dp;
    return dp;
}

/*
 Acts as a wrapper that initializes and cleans up after dwarf API.
 */
void dwarf_processor::getSymbolInfo(const char *dwarf_path) {



    int status;
    int fd = open(dwarf_path,O_RDONLY);
    if (fd <0)
        throw std::runtime_error("Cannot open tracee dwarf file.");
    status = dwarf_init(fd, DW_DLC_READ, NULL, NULL, &dbg, NULL);

    processCompilationUnits();

    if (status != DW_DLV_OK)
        throw std::runtime_error("libdwarf initialization failed.");
    status = dwarf_finish(dbg, NULL);
    if (status != DW_DLV_OK)
        throw std::runtime_error("libdwarf deallocation failed.");
    close(fd);


}
/*
 Iterates through DIEs of compilation units that comprise the given DWARF file, visiting each along the way.
 Iteration stops when the global symbol definition is found inside the current CU.
 */
void dwarf_processor::processCompilationUnits() {
    bool symbol_def_found = false;
    while (!symbol_def_found) {
        Dwarf_Die cu_die = 0;
        int res ;

        //change the current CU
        res = dwarf_next_cu_header(dbg,NULL,
                NULL, NULL, NULL,
                NULL, NULL);

        if(res == DW_DLV_ERROR)
            throw std::runtime_error("Error in dwarf_next_cu_header\n");
        if(res == DW_DLV_NO_ENTRY) return;


        //goes to the root of the current CU, since the second argument is NULL
        res = dwarf_siblingof(dbg,NULL,&cu_die,NULL);

        if(res == DW_DLV_ERROR)
            throw std::runtime_error("Error in dwarf_siblingof on CU die \n");
        if(res == DW_DLV_NO_ENTRY)
            throw std::runtime_error("The impossible has happend.");

        symbol_def_found = visitCompilationUnit(cu_die);

        dwarf_dealloc(dbg,cu_die,DW_DLA_DIE);
    }

}
/*
 *For a given DIE that refers to a certain CU, checks whether some of its first level DIEs (global symbols) refer to
 *the target global variable defintion.
 */
bool dwarf_processor::visitCompilationUnit(Dwarf_Die &cu_die) {

    Dwarf_Die global_die;
    int res;

    //address size is specific for each compilation unit
    if ((res = dwarf_get_address_size(dbg, &cu_address_size, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_get_address_size");

    //descends into level 1 (from level 0)
    res = dwarf_child(cu_die,&global_die,NULL);
    //iterates through first level DIE's
    while (res == DW_DLV_OK) {
        if (isTargetVariableDefinition(global_die)) return true;
        res = dwarf_siblingof(dbg, global_die, &global_die, NULL);
    }



    return false;


}
//inspection of a given first level DIE
bool dwarf_processor::isTargetVariableDefinition(Dwarf_Die &global_die) {
    const char * symbolName = symbol::getSymbol().getName().c_str();
    int res;

    /*
     *Declaration of variables where side effects of the libdwarf function will be written to.
     */
    Dwarf_Attribute attr;
    char * global_name, *type_name;
    Dwarf_Bool is_declaration;
    Dwarf_Unsigned expr_len;
    Dwarf_Ptr expr;
    Dwarf_Half tag, form;

    Dwarf_Off type_die_offset;
    Dwarf_Die var_type;
    Dwarf_Unsigned type_size;


    if ((res = dwarf_tag(global_die, &tag, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_tag - global");
    if (tag != DW_TAG_variable) return false;

    if ((res = dwarf_hasattr(global_die, DW_AT_declaration, &is_declaration, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_hasattr - declaration");
    if (is_declaration != 0) return false;//looking for definition, not a declaration.

    if ((res = dwarf_diename(global_die, &global_name, NULL)) != DW_DLV_OK)
        if (res == DW_DLV_NO_ENTRY) return false;
        else throw std::runtime_error("problem in dwarf_diename - variable name");
    if (strcmp(global_name, symbolName) != 0) return false;

    symbol::getSymbol().setGlobalVariableFoundTrue();
    //searching for variable offset
    if ((res = dwarf_attr(global_die, DW_AT_location, &attr, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_attr - location");
    if ((res = dwarf_whatform(attr, &form, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_whatform");
    if (form != DW_FORM_exprloc)
        throw std::runtime_error("only DW_FORM_exprloc supported for global variable definition entries - please use the specified environment.");
    if ((res = dwarf_formexprloc(attr, &expr_len,&expr, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_formexprloc");
    if (expr_len == 0 || (static_cast<unsigned char *>(expr))[0] != static_cast<unsigned char>(DW_OP_addr))
        throw std::runtime_error("Only DW_OP_addr operation supported in formexprloc.");

    {
        uint64_t offset = 0;
         //expr holds the offset value in the little-endian format
        for (int i = 1; i < expr_len; i++)
            offset |= ((static_cast<unsigned char *>(expr))[i] << (8*(i-1)));
        symbol::getSymbol().setOffset(offset);
    }

    //get the variable type DIE
    if ((res = dwarf_attr(global_die, DW_AT_type, &attr, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_attr - type");
    if (res = dwarf_global_formref(attr, &type_die_offset, NULL) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_global_formref - searching for type DIE ");
    if (res = dwarf_offdie(dbg, type_die_offset, &var_type, NULL) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_offdie - searching for type DIE ");
    if ((res = dwarf_tag(var_type, &tag, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_tag - type");


    if (tag != DW_TAG_base_type) return true; // found the variable, but we are only interested in the integer types.
    symbol::getSymbol().setBaseTypeTrue();

    if ((res = dwarf_diename(var_type, &type_name, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_diename - type name");
    if ((res = dwarf_bytesize(var_type, &type_size, NULL)) != DW_DLV_OK)
        throw std::runtime_error("problem in dwarf_bytesize - type size");
    symbol::getSymbol().setSize(type_size);
    symbol::getSymbol().setTypeName(type_name);


    return true;
}



