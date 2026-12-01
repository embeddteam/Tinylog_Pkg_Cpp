function(tinylog_add_test name)
    add_executable(tinylog_test_${name} test_${name}.cpp)
    target_link_libraries(tinylog_test_${name} PRIVATE tinylog)
    target_compile_features(tinylog_test_${name} PRIVATE cxx_std_20)

    if(MINGW)
        # Link the runtime statically so the test executables do not depend on
        # whichever libstdc++/libgcc DLL happens to come first in PATH.
        target_link_options(tinylog_test_${name} PRIVATE -static)
    endif()

    if(MSVC)
        target_compile_options(tinylog_test_${name} PRIVATE /W4)
    else()
        target_compile_options(tinylog_test_${name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    add_test(NAME ${name} COMMAND tinylog_test_${name})
    set_tests_properties(${name} PROPERTIES LABELS "tinylog" TIMEOUT 60)
endfunction()

tinylog_add_test(format_n)
tinylog_add_test(print)
tinylog_add_test(macros)
tinylog_add_test(api)
tinylog_add_test(compile_time)

# The static_assert diagnostics are part of the public API. Each negative case is
# compiled by CTest and must be rejected by the compiler.
set(TINYLOG_COMPILE_FAIL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/compile_fail")
set(TINYLOG_COMPILE_FAIL_VALID "${TINYLOG_COMPILE_FAIL_DIR}/valid.cpp")

foreach(case IN ITEMS argument_count_too_few argument_count_too_many invalid_brace unsupported_type
                      embedded_nul)
    add_test(
        NAME compile_fail_${case}
        COMMAND
            ${CMAKE_COMMAND} -DTINYLOG_COMPILER=${CMAKE_CXX_COMPILER}
            -DTINYLOG_COMPILER_ID=${CMAKE_CXX_COMPILER_ID}
            -DTINYLOG_SOURCE=${TINYLOG_COMPILE_FAIL_DIR}/${case}.cpp
            -DTINYLOG_VALID_SOURCE=${TINYLOG_COMPILE_FAIL_VALID}
            -DTINYLOG_INCLUDE=${tinylog_SOURCE_DIR}/Inc
            -DTINYLOG_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/compile_fail/${case} -P
            ${CMAKE_CURRENT_SOURCE_DIR}/expect_compile_failure.cmake)
    set_tests_properties(compile_fail_${case} PROPERTIES LABELS "tinylog;compile" TIMEOUT 120)
endforeach()
