cmake_minimum_required(VERSION 4.1)
project(weak_2 C)

set(CMAKE_C_STANDARD 99)

add_executable(weak_2 main.c
        sort_bus_lines.c
        test_bus_lines.c
        sort_bus_lines.h
        test_bus_lines.h)

# check Memory Leaks (AddressSanitizer)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -g")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")