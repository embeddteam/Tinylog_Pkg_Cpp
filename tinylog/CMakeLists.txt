cmake_minimum_required(VERSION 3.14)
project(tinylog LANGUAGES CXX)

add_library(tinylog INTERFACE)
target_include_directories(tinylog INTERFACE Inc)
target_compile_features(tinylog INTERFACE cxx_std_20)
