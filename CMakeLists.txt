cmake_minimum_required(VERSION 3.20)
project (aoc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# #embed is standard in C++26, but clang still flags it as an extension
add_compile_options(-Wno-c23-extensions)

add_executable(day1 1/main.cpp)
add_executable(day1_optimal 1/optimal.cpp)
