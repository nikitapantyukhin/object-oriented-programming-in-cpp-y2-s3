cmake_minimum_required(VERSION 3.24)

project(lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(lab6_lib
    src/workload.cpp
    src/department.cpp
    src/criterion.cpp
    src/services.cpp
)

target_include_directories(lab6_lib PUBLIC src)

add_executable(lab6_main main.cpp)
target_link_libraries(lab6_main lab6_lib)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab6_tests tests/test_variant.cpp)
target_link_libraries(lab6_tests lab6_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab6_tests)
