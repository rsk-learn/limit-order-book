cmake_minimum_required(VERSION 3.20)
project(limit_order_book LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic -Wshadow)

# Library
add_library(lob
    src/Book.cpp
    src/Order.cpp
)

target_include_directories(lob PUBLIC src)

# Main executable
add_executable(lob_main main.cpp)
target_link_libraries(lob_main PRIVATE lob)

# Tests
add_executable(lob_tests
    tests/test_lob.cpp
)

target_link_libraries(lob_tests PRIVATE lob)
