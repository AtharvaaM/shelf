cmake_minimum_required(VERSION 3.20)
project(shelf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(shelf_core src/item.cpp src/library.cpp)
target_include_directories(shelf_core PUBLIC include)

add_executable(shelf src/main.cpp)
target_compile_options(shelf_core PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(shelf PRIVATE shelf_core)

enable_testing()
add_executable(shelf_test tests/test.cpp)
target_link_libraries(shelf_test PRIVATE shelf_core)
target_compile_options(shelf_test PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME shelf_test COMMAND shelf_test)