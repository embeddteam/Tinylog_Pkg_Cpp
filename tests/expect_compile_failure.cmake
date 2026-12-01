# Compiles one of the tests/compile_fail sources and checks that it is rejected.
# The negative case is preceded by a positive control so that broken flags or an
# unavailable toolchain cannot be mistaken for a successful negative test.

foreach(variable IN ITEMS TINYLOG_COMPILER TINYLOG_SOURCE TINYLOG_VALID_SOURCE TINYLOG_INCLUDE
                           TINYLOG_OUTPUT_DIR)
    if(NOT DEFINED ${variable})
        message(FATAL_ERROR "Missing required variable ${variable}")
    endif()
endforeach()

file(MAKE_DIRECTORY "${TINYLOG_OUTPUT_DIR}")

get_filename_component(compiler_name "${TINYLOG_COMPILER}" NAME)
string(TOLOWER "${compiler_name}" compiler_name)

if(TINYLOG_COMPILER_ID STREQUAL "MSVC" OR compiler_name MATCHES "^cl(\\.exe)?$"
   OR compiler_name MATCHES "clang-cl")
    set(object_extension ".obj")
    set(compiler_flags /nologo /std:c++20 /EHsc "/I${TINYLOG_INCLUDE}" /c)
    set(output_flag "/Fo")
else()
    set(object_extension ".o")
    set(compiler_flags -std=c++20 "-I${TINYLOG_INCLUDE}" -c)
    set(output_flag "-o")
endif()

function(tinylog_compile source object result_var)
    execute_process(
        COMMAND "${TINYLOG_COMPILER}" ${compiler_flags} "${source}" "${output_flag}" "${object}"
        RESULT_VARIABLE result
        OUTPUT_VARIABLE standard_output
        ERROR_VARIABLE standard_error)
    if(NOT result EQUAL 0)
        message(STATUS "Compiler output for ${source}:\n${standard_output}\n${standard_error}")
    endif()
    set(${result_var}
        "${result}"
        PARENT_SCOPE)
endfunction()

set(valid_object "${TINYLOG_OUTPUT_DIR}/valid${object_extension}")
tinylog_compile("${TINYLOG_VALID_SOURCE}" "${valid_object}" valid_result)
if(NOT valid_result EQUAL 0)
    message(FATAL_ERROR "The positive control failed to compile; cannot validate the compiler flags.")
endif()

set(invalid_object "${TINYLOG_OUTPUT_DIR}/invalid${object_extension}")
tinylog_compile("${TINYLOG_SOURCE}" "${invalid_object}" invalid_result)
if(invalid_result EQUAL 0)
    message(FATAL_ERROR "Expected ${TINYLOG_SOURCE} to be rejected, but it compiled successfully.")
endif()

message(STATUS "Rejected as expected: ${TINYLOG_SOURCE}")
