#include "stdout_capture.hpp"
#include "test_support.hpp"

#include <string>

int main()
{
    using tinylog_test::capture_output;

    int result = -1;
    char buffer[32]{};

    // TINYLOG_PRINT / TINYLOG_PRINTLN with a plain format string.
    std::string output = capture_output([&] { result = TINYLOG_PRINT("hello"); });
    TINYLOG_TEST_STR_EQ(output, "hello");
    TINYLOG_TEST_EQ(result, 5);

    output = capture_output([&] { result = TINYLOG_PRINTLN("hello"); });
    TINYLOG_TEST_STR_EQ(output, "hello\n");
    TINYLOG_TEST_EQ(result, 6);

    output = capture_output([&] { result = TINYLOG_PRINT("{}", 42); });
    TINYLOG_TEST_STR_EQ(output, "42");
    TINYLOG_TEST_EQ(result, 2);

    output = capture_output([&] { result = TINYLOG_PRINTLN("{} {}", 1, 2); });
    TINYLOG_TEST_STR_EQ(output, "1 2\n");
    TINYLOG_TEST_EQ(result, 4);

    output = capture_output([&] { result = TINYLOG_PRINT("{{}}"); });
    TINYLOG_TEST_STR_EQ(output, "{}");
    TINYLOG_TEST_EQ(result, 2);

    output = capture_output([&] { result = TINYLOG_PRINTLN("{}", 1.5); });
    TINYLOG_TEST_STR_EQ(output, "1.5\n");
    TINYLOG_TEST_EQ(result, 4);

    // TINYLOG_FORMAT_N with a pointer and an explicit size.
    result = TINYLOG_FORMAT_N(buffer, sizeof buffer, "{}", 42);
    TINYLOG_TEST_EQ(result, 2);
    TINYLOG_TEST_STR_EQ(buffer, "42");

    result = TINYLOG_FORMAT_N(buffer, sizeof buffer, "{} + {}", 1, 2);
    TINYLOG_TEST_EQ(result, 5);
    TINYLOG_TEST_STR_EQ(buffer, "1 + 2");

    result = TINYLOG_FORMAT_N(buffer, sizeof buffer, "constant");
    TINYLOG_TEST_EQ(result, 8);
    TINYLOG_TEST_STR_EQ(buffer, "constant");

    result = TINYLOG_FORMAT_N(buffer, sizeof buffer, "{{}}");
    TINYLOG_TEST_EQ(result, 2);
    TINYLOG_TEST_STR_EQ(buffer, "{}");

    // TINYLOG_FORMAT_N with an array buffer (size is deduced).
    result = TINYLOG_FORMAT_N(buffer, "{}", 77);
    TINYLOG_TEST_EQ(result, 2);
    TINYLOG_TEST_STR_EQ(buffer, "77");

    result = TINYLOG_FORMAT_N(buffer, "{} = {}", "answer", 42);
    TINYLOG_TEST_EQ(result, 11);
    TINYLOG_TEST_STR_EQ(buffer, "answer = 42");

    result = TINYLOG_FORMAT_N(buffer, "array");
    TINYLOG_TEST_EQ(result, 5);
    TINYLOG_TEST_STR_EQ(buffer, "array");

    // Truncation follows snprintf semantics.
    char small[5]{};
    result = TINYLOG_FORMAT_N(small, sizeof small, "truncated");
    TINYLOG_TEST_EQ(result, 9);
    TINYLOG_TEST_STR_EQ(small, "trun");

    return tinylog_test::summary("macros");
}
