#include "stdout_capture.hpp"
#include "test_support.hpp"

#include <string>

int main()
{
    using tinylog_test::capture_output;

    int result = -1;

    std::string output = capture_output([&] { result = tinylog::print<"hello">(); });
    TINYLOG_TEST_STR_EQ(output, "hello");
    TINYLOG_TEST_EQ(result, 5);

    output = capture_output([&] { result = tinylog::println<"hello">(); });
    TINYLOG_TEST_STR_EQ(output, "hello\n");
    TINYLOG_TEST_EQ(result, 6);

    output = capture_output([&] { result = tinylog::println(); });
    TINYLOG_TEST_STR_EQ(output, "\n");
    TINYLOG_TEST_EQ(result, 1);

    output = capture_output([&] { result = tinylog::println<"">(); });
    TINYLOG_TEST_STR_EQ(output, "\n");
    TINYLOG_TEST_EQ(result, 1);

    output = capture_output([&] { result = tinylog::print<"">(); });
    TINYLOG_TEST_STR_EQ(output, "");
    TINYLOG_TEST_EQ(result, 0);

    output = capture_output([&] { result = tinylog::print<"{}">(42); });
    TINYLOG_TEST_STR_EQ(output, "42");
    TINYLOG_TEST_EQ(result, 2);

    output = capture_output([&] { result = tinylog::println<"{}">(42); });
    TINYLOG_TEST_STR_EQ(output, "42\n");
    TINYLOG_TEST_EQ(result, 3);

    output = capture_output([&] { result = tinylog::print<"{} + {} = {}">(1, 2, 3); });
    TINYLOG_TEST_STR_EQ(output, "1 + 2 = 3");
    TINYLOG_TEST_EQ(result, 9);

    output = capture_output([&] { result = tinylog::println<"{} {}">("left", 7); });
    TINYLOG_TEST_STR_EQ(output, "left 7\n");
    TINYLOG_TEST_EQ(result, 7);

    output = capture_output([&] { result = tinylog::print<"{{}}">(); });
    TINYLOG_TEST_STR_EQ(output, "{}");
    TINYLOG_TEST_EQ(result, 2);

    output = capture_output([&] { result = tinylog::print<"100%">(); });
    TINYLOG_TEST_STR_EQ(output, "100%");
    TINYLOG_TEST_EQ(result, 4);

    output = capture_output([&] { result = tinylog::println<"%{}%%">(5); });
    TINYLOG_TEST_STR_EQ(output, "%5%%\n");
    TINYLOG_TEST_EQ(result, 5);

    output = capture_output([&] { result = tinylog::print<"{}">(1.25); });
    TINYLOG_TEST_STR_EQ(output, "1.25");
    TINYLOG_TEST_EQ(result, 4);

    output = capture_output([&] {
        result = tinylog::print<"a">();
        result += tinylog::print<"b">();
        result += tinylog::println<"c">();
    });
    TINYLOG_TEST_STR_EQ(output, "abc\n");
    TINYLOG_TEST_EQ(result, 4);

    // The _fmt literal overloads.
    output = capture_output([&] { result = tinylog::print("{}"_fmt, 42); });
    TINYLOG_TEST_STR_EQ(output, "42");
    TINYLOG_TEST_EQ(result, 2);

    output = capture_output([&] { result = tinylog::println("{} + {}"_fmt, 1, 2); });
    TINYLOG_TEST_STR_EQ(output, "1 + 2\n");
    TINYLOG_TEST_EQ(result, 6);

    return tinylog_test::summary("print");
}
