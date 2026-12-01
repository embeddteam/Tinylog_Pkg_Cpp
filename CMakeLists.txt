cmake_minimum_required(VERSION 3.14)
project(tinylog_workspace LANGUAGES CXX)

option(TINYLOG_BUILD_TESTS "Build the tinylog test suite" ON)
option(TINYLOG_BUILD_EXAMPLES "Build the tinylog examples" ON)

add_subdirectory(tinylog)

if(TINYLOG_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(TINYLOG_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
