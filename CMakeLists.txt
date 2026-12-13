cmake_minimum_required(VERSION 3.20)
project(shelf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(shelf src/main.cpp)
target_compile_options(shelf PRIVATE -Wall -Wextra -Wpedantic)