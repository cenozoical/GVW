This is the repository for the Global variable watcher project. 

The goal of the task is to develop a command-line utility which can trace reads and writes of a global variable in another program. Example: tracee --var <symbol> --exec <path> [-- arg1 ... argN]. For it to be possibe, the program being traced needs to be compiled with debug information (for instance, -g flag on gcc).

The project was built on Ubuntu 20.04 using gcc 9.4.0 toolchain ("gcc (Ubuntu 9.4.0-1ubuntu1~20.04.2) 9.4.0").

Directory "tracer" and "tracee" represent the project repositories for the utility and the example tracee program. The provided makefile, builds tracer and tracee program and runs the utility with an example arguments.