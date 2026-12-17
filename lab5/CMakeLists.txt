cmake_minimum_required(VERSION 3.20)
project(lab05 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic -fsanitize=address -fno-omit-frame-pointer)
add_link_options(-fsanitize=address)

add_library(lab05_lib
    src/student.cpp
    src/selector.cpp
    src/selection.cpp
    src/student_tree.cpp
)

target_include_directories(lab05_lib PUBLIC src)

add_executable(lab05_main main.cpp)
target_link_libraries(lab05_main PRIVATE lab05_lib)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab05_tests tests/test_variant.cpp)
target_link_libraries(lab05_tests PRIVATE lab05_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab05_tests DISCOVERY_MODE PRE_TEST)
