cmake_minimum_required(VERSION 4.0)
project(tracee)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_CXX_FLAGS -pthread)
add_compile_options(-g)
add_executable(tracee main.cpp
        global_vars.h
        global_vars.cpp)

