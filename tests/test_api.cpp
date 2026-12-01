#include "stdout_capture.hpp"
#include "test_support.hpp"

#include <string>

int main()
{
    using tinylog_test::capture_output;

    // A format tag can be stored and reused.
    constexpr auto tag = "{} + {}"_fmt;
    char buffer[32]{};

    int written = tinylog::format_n(buffer, sizeof buffer, tag, 20, 22);
    TINYLOG_TEST_EQ(written, 7);
    TINYLOG_TEST_STR_EQ(buffer, "20 + 22");

    char array_buffer[32]{};
    written = tinylog::format_n(array_buffer, tag, 1, 2);
    TINYLOG_TEST_EQ(written, 5);
    TINYLOG_TEST_STR_EQ(array_buffer, "1 + 2");

    constexpr auto empty_tag = ""_fmt;
    written = tinylog::format_n(buffer, sizeof buffer, empty_tag);
    TINYLOG_TEST_EQ(written, 0);
    TINYLOG_TEST_STR_EQ(buffer, "");

    // Tags work with print and println as well.
    int result = -1;
    std::string output = capture_output([&] { result = tinylog::print(tag, 4, 5); });
    TINYLOG_TEST_STR_EQ(output, "4 + 5");
    TINYLOG_TEST_EQ(result, 5);

    output = capture_output([&] { result = tinylog::println(tag, 40, 2); });
    TINYLOG_TEST_STR_EQ(output, "40 + 2\n");
    TINYLOG_TEST_EQ(result, 7);

    output = capture_output([&] { result = tinylog::print(empty_tag); });
    TINYLOG_TEST_STR_EQ(output, "");
    TINYLOG_TEST_EQ(result, 0);

    // Braces and percent signs are escaped by the translation step.
    written = tinylog::format_n(buffer, sizeof buffer, "{{{}}} 100%"_fmt, 7);
    TINYLOG_TEST_EQ(written, 8);
    TINYLOG_TEST_STR_EQ(buffer, "{7} 100%");

    // The literal forwards all supported argument types.
    written = tinylog::format_n(buffer, sizeof buffer, "{} {} {} {}"_fmt, static_cast<short>(-1), 2u, 3.5,
                                "text");
    TINYLOG_TEST_EQ(written, 13);
    TINYLOG_TEST_STR_EQ(buffer, "-1 2 3.5 text");

    return tinylog_test::summary("api");
}
