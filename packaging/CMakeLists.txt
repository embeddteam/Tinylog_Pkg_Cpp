# Standalone CMake project for the published release archive.
#
# The release workflow copies this file plus the public headers and VERSION into
# TinyLog_v<version>/, so the archive can be consumed directly by CPM.cmake:
#
#   CPMAddPackage(
#       NAME tinylog
#       URL https://github.com/embeddteam/Tinylog_Pkg_Cpp/releases/download/v1.0.0/TinyLog_v1.0.0.zip
#   )
#   target_link_libraries(my_target PRIVATE tinylog)
#
# Unlike the repository root project it builds nothing but the INTERFACE target.
cmake_minimum_required(VERSION 3.14)

set(TINYLOG_VERSION "0.0.0")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION")
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" TINYLOG_VERSION)
    string(STRIP "${TINYLOG_VERSION}" TINYLOG_VERSION)
endif()

project(tinylog VERSION "${TINYLOG_VERSION}" LANGUAGES CXX)

add_library(tinylog INTERFACE)
target_include_directories(tinylog INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Inc")
target_compile_features(tinylog INTERFACE cxx_std_20)
