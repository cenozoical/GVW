cmake_minimum_required(VERSION 4.0)
project(tracer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS -pthread)

add_executable(
        tracer tracer/main.cpp
        tracer/utilities.h
        tracer/utilities.cpp
        tracer/symbol.h
        tracer/symbol.cpp
        tracer/tracer.h
        tracer/tracer.cpp
        tracer/x86_64_debug_manager.h
        tracer/x86_64_debug_manager.cpp
        tracer/variable_manager.cpp
        tracer/variable_manager.h
        tracer/dwarf_processor.h
        tracer/dwarf_processor.cpp
)
find_library(LIBDWARF_LIBRARY NAMES dwarf)

if(LIBDWARF_LIBRARY)
    # Link the library to your executable target
    target_link_libraries(tracer PUBLIC ${LIBDWARF_LIBRARY})
else()
    message(FATAL_ERROR "libdwarf not found!")
endif()

add_library(src_to_be_tested
        tracer/utilities.h
        tracer/utilities.cpp
        tracer/symbol.h
        tracer/symbol.cpp)



target_sources(src_to_be_tested
        PUBLIC FILE_SET HEADERS
        BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/tracer"
        FILES "tracer/utilities.h" "tracer/symbol.h"
)
add_subdirectory(Google_tests)