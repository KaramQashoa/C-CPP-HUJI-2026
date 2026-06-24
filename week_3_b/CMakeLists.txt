cmake_minimum_required(VERSION 4.1)
project(week_3_b C)

set(CMAKE_C_STANDARD 99)

add_executable(tweets_generator tweets_generator.c markov_chain.c linked_list.c)
add_executable(snakes_and_ladders snakes_and_ladders.c markov_chain.c linked_list.c)

# check Memory Leaks (AddressSanitizer)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -g")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
