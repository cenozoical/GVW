cmake_minimum_required(VERSION 4.0)
project(tracer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS -pthread)
add_executable(tracer main.cpp
        utilities.h
        utilities.cpp
        symbol.h
        tracer.h
        tracer.cpp
        ptrace_utilities.h
        ptrace_utilities.cpp)
