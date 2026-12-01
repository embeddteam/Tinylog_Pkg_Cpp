#include "test_support.hpp"

#include <string>

int main()
{
    using tinylog_test::format_to_string;

    // Literal text, empty formats and multiple fields.
    TINYLOG_TEST_STR_EQ(format_to_string<"">(), "");
    TINYLOG_TEST_STR_EQ(format_to_string<"hello">(), "hello");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(42), "42");
    TINYLOG_TEST_STR_EQ(format_to_string<"{} + {} = {}">(1, 2, 3), "1 + 2 = 3");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}|{}|{}">(1, 2, 3), "1|2|3");

    // Escaped braces and literal percent signs.
    TINYLOG_TEST_STR_EQ(format_to_string<"{{}}">(), "{}");
    TINYLOG_TEST_STR_EQ(format_to_string<"{{{{}}}}">(), "{{}}");
    TINYLOG_TEST_STR_EQ(format_to_string<"{{{}}}">(7), "{7}");
    TINYLOG_TEST_STR_EQ(format_to_string<"{{{}}} {{{}}}">(1, 2), "{1} {2}");
    TINYLOG_TEST_STR_EQ(format_to_string<"100%">(), "100%");
    TINYLOG_TEST_STR_EQ(format_to_string<"%{}%%">(5), "%5%%");

    // Character-like and boolean conversions are promoted to integers.
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(static_cast<char>('A')), "A");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(true), "1");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(false), "0");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(static_cast<signed char>(-5)), "-5");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(static_cast<unsigned char>(250)), "250");

    // Integer conversions.
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(static_cast<short>(-1234)), "-1234");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(static_cast<unsigned short>(65535)), "65535");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(-42), "-42");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(4294967295u), "4294967295");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(static_cast<long>(-1234567890L)), "-1234567890");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(static_cast<unsigned long>(1234567890UL)), "1234567890");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(-1234567890123LL), "-1234567890123");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(1234567890123ULL), "1234567890123");

    // Floating point conversions.
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(1.5f), "1.5");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(2.25), "2.25");
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(3.75L), "3.75");

    // String pointers.
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">("world"), "world");
    char mutable_text[] = "mutable";
    TINYLOG_TEST_STR_EQ(format_to_string<"{}">(mutable_text), "mutable");
    TINYLOG_TEST_STR_EQ(format_to_string<"[{}]">(""), "[]");

    // Return value reports the number of characters written.
    char buffer[32]{};
    int written = tinylog::format_n<"{}">(buffer, sizeof buffer, 12345);
    TINYLOG_TEST_EQ(written, 5);
    TINYLOG_TEST_STR_EQ(buffer, "12345");

    written = tinylog::format_n<"abc">(buffer, sizeof buffer);
    TINYLOG_TEST_EQ(written, 3);
    TINYLOG_TEST_STR_EQ(buffer, "abc");

    written = tinylog::format_n<"{{}}">(buffer, sizeof buffer);
    TINYLOG_TEST_EQ(written, 2);
    TINYLOG_TEST_STR_EQ(buffer, "{}");

    // snprintf semantics: truncation still returns the required size.
    char small[6]{};
    written = tinylog::format_n<"abcdefgh">(small, sizeof small);
    TINYLOG_TEST_EQ(written, 8);
    TINYLOG_TEST_STR_EQ(small, "abcde");

    // A null buffer with zero size measures the required length.
    written = tinylog::format_n<"{}">(nullptr, 0, 12345);
    TINYLOG_TEST_EQ(written, 5);
    written = tinylog::format_n<"">(nullptr, 0);
    TINYLOG_TEST_EQ(written, 0);

    // The _fmt literal and the array overload of format_n.
    char array_buffer[32]{};
    written = tinylog::format_n(array_buffer, "{}"_fmt, 99);
    TINYLOG_TEST_EQ(written, 2);
    TINYLOG_TEST_STR_EQ(array_buffer, "99");

    char pointer_buffer[32]{};
    written = tinylog::format_n(pointer_buffer, sizeof pointer_buffer, "{}"_fmt, 123);
    TINYLOG_TEST_EQ(written, 3);
    TINYLOG_TEST_STR_EQ(pointer_buffer, "123");

    return tinylog_test::summary("format_n");
}
