cmake_minimum_required(VERSION 3.20)
project(shelf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(shelf_core src/item.cpp)
target_include_directories(shelf_core PUBLIC include)
target_compile_options(shelf_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(shelf src/main.cpp)
target_compile_options(shelf_core PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(shelf PRIVATE shelf_core)
