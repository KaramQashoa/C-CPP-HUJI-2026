cmake_minimum_required(VERSION 4.1)
project(weak_3 C)

set(CMAKE_C_STANDARD 99)

add_executable(weak_3 tweets_generator.c
        linked_list.c
        linked_list.h
        markov_chain.c
        markov_chain.h)

# check Memory Leaks (AddressSanitizer)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -g")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
