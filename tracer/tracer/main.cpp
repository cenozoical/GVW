#include <sys/ptrace.h>
#include <sys/uio.h>
#include <elf.h>
#include <cstdio>
#include <iostream>
#include <cstdio>
#include <memory>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <cerrno>

#include "dwarf_processor.h"
#include "utilities.h"
#include "symbol.h"
#include "tracer.h"
#include "x86_64_debug_manager.h"
#include "variable_manager.h"

using namespace std;


int main(int argc, const char* argv[]) {

    try {

       utilities::argv_info arguments= utilities::getSymbolAndTracee(argc, argv);
        symbol::getSymbol().setName(arguments.symbol_name);
        dwarf_processor::getDwarfProcessor().getSymbolInfo(arguments.tracee_path);

        if (!symbol::getSymbol().isglobalVariableFound()) throw runtime_error("Specified global variable not found.");
        symbol::getSymbol().perform_type_check();


        x86_64_debug_manager::getManager().calculateDebugControlRegister();
        pid_t child = fork();
        if(child == 0) {


            if (ptrace(PTRACE_TRACEME, 0, NULL, NULL)==-1)throw runtime_error("TRACEME child main");
            execv(arguments.tracee_path, arguments.tracee_args);
        }
        else {
            int status;

            waitpid(child, &status, 0);

            uint64_t aslr_base_address = utilities::getBaseAddress(child, arguments.tracee);
            variable_manager::getVariableManager().setupManager( aslr_base_address);

            //read the initial variable value
            variable_manager::getVariableManager().readValueFromTracee(child);

            x86_64_debug_manager::getManager().configureTraceeThread(child);


            //making sure that child's main thread reports creation of the new threads
            if (ptrace(PTRACE_SETOPTIONS, child, 0, PTRACE_O_TRACECLONE) == -1)
                throw std::runtime_error("ptrace(PTRACE_SETOPTIONS)");
            if (ptrace(PTRACE_CONT, child, NULL, NULL)==-1)throw runtime_error("CONT child main");
            process_tracee_signals();

       }
        free(arguments.tracee_args);
    }

    catch (exception &e) {
        if (errno != 0 )
            perror(e.what());
        else cerr << e.what();
        exit(9);
    }


}