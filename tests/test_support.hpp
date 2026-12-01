#pragma once

#include "tinylog.hpp"

#include <cstddef>
#include <cstdio>
#include <string>
#include <string_view>

namespace tinylog_test {

inline int& checks() noexcept
{
    static int value = 0;
    return value;
}

inline int& failures() noexcept
{
    static int value = 0;
    return value;
}

inline void fail(const char* file, int line, std::string_view expression)
{
    ++failures();
    std::fprintf(stderr, "%s(%d): FAILED: %.*s\n", file, line, static_cast<int>(expression.size()),
                 expression.data());
}

inline void fail_text(const char* file, int line, std::string_view expression, std::string_view actual,
                      std::string_view expected)
{
    ++failures();
    std::fprintf(stderr,
                 "%s(%d): FAILED: %.*s\n"
                 "  actual:   \"%.*s\"\n"
                 "  expected: \"%.*s\"\n",
                 file, line, static_cast<int>(expression.size()), expression.data(),
                 static_cast<int>(actual.size()), actual.data(), static_cast<int>(expected.size()),
                 expected.data());
}

inline int summary(const char* suite)
{
    std::fprintf(stderr, "%s: %d check(s), %d failure(s)\n", suite, checks(), failures());
    return failures() == 0 ? 0 : 1;
}

template <tinylog::detail::literal Format, class... Args>
std::string format_to_string(Args... args)
{
    char buffer[1024]{};
    const int written = tinylog::format_n<Format>(buffer, sizeof buffer, args...);
    if (written < 0 || static_cast<std::size_t>(written) >= sizeof buffer)
        return "<formatting failed>";
    return std::string{buffer, static_cast<std::size_t>(written)};
}

} // namespace tinylog_test

#define TINYLOG_TEST_CHECK(condition)                                                              \
    do {                                                                                           \
        ++::tinylog_test::checks();                                                                \
        if (!(condition))                                                                          \
            ::tinylog_test::fail(__FILE__, __LINE__, #condition);                                  \
    } while (false)

#define TINYLOG_TEST_EQ(actual, expected)                                                          \
    do {                                                                                           \
        ++::tinylog_test::checks();                                                                \
        const auto& actual_value = (actual);                                                       \
        const auto& expected_value = (expected);                                                   \
        if (!(actual_value == expected_value))                                                     \
            ::tinylog_test::fail(__FILE__, __LINE__, #actual " == " #expected);                    \
    } while (false)

#define TINYLOG_TEST_STR_EQ(actual, expected)                                                      \
    do {                                                                                           \
        ++::tinylog_test::checks();                                                                \
        const auto actual_value = (actual);                                                        \
        const auto expected_value = (expected);                                                    \
        const std::string_view actual_view{actual_value};                                          \
        const std::string_view expected_view{expected_value};                                      \
        if (actual_view != expected_view)                                                          \
            ::tinylog_test::fail_text(__FILE__, __LINE__, #actual, actual_view, expected_view);    \
    } while (false)
