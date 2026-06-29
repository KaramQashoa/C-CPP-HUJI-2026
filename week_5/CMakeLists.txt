cmake_minimum_required(VERSION 4.1)
project(week_5)

set(CMAKE_CXX_STANDARD 20)

add_executable(week_5 main.cpp
        Movie.h
        RecommendationSystem.h
        RecommendationSystemLoader.h
        User.h
        UsersLoader.h
        Movie.cpp
        User.cpp
        RecommendationSystem.cpp
        RecommendationSystemLoader.cpp
        UsersLoader.cpp
        tests/SOURCE_PATH.h)



# check Memory Leaks (AddressSanitizer)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -g")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")

