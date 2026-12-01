# Every example is a standalone executable linked against the header-only
# `tinylog` interface target. Set TINYLOG_BUILD_EXAMPLES=ON to build them.
set(TINYLOG_EXAMPLE_TARGETS)

function(tinylog_add_example name)
    set(target tinylog_example_${name})
    add_executable(${target} ${name}.cpp)
    target_link_libraries(${target} PRIVATE tinylog)
    target_compile_features(${target} PRIVATE cxx_std_20)

    if(MINGW)
        # Match the test suite: no dependency on a libstdc++ DLL from PATH.
        target_link_options(${target} PRIVATE -static)
    endif()

    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    set(TINYLOG_EXAMPLE_TARGETS ${TINYLOG_EXAMPLE_TARGETS} ${target} PARENT_SCOPE)
endfunction()

tinylog_add_example(hello)
tinylog_add_example(format_n)
tinylog_add_example(fmt_literal)
tinylog_add_example(macros)

# Convenience target that builds all examples: `cmake --build . --target tinylog_examples`
add_custom_target(tinylog_examples DEPENDS ${TINYLOG_EXAMPLE_TARGETS})
