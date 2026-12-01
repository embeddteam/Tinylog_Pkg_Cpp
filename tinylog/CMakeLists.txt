# The library itself: a single header-only interface target. Tests and examples
# live outside this directory and are wired up by the CMakeLists.txt above.
project(tinylog LANGUAGES CXX)

add_library(tinylog INTERFACE)
target_include_directories(tinylog INTERFACE Inc)
target_compile_features(tinylog INTERFACE cxx_std_20)
