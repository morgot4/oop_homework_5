cmake_minimum_required(VERSION 3.15)
project(lab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.tar.gz
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include_directories(include)


add_executable(lab_work main.cpp)

enable_testing()
add_executable(tests tests/tests.cpp)
target_link_libraries(tests gtest_main)
add_test(NAME tests COMMAND tests)
