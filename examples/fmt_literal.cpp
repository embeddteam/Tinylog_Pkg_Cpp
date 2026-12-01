// Reusable format tags created with the `_fmt` user-defined literal.
#include <tinylog.hpp>

#include <cstdio>

int main()
{
    // A tag can be stored in a constexpr variable and reused. Keeping it
    // constexpr means the format is still validated at compile time.
    constexpr auto sum = "{} + {}"_fmt;
    constexpr auto pair = "[{}: {}]"_fmt;

    char buffer[32]{};

    int written = tinylog::format_n(buffer, sizeof buffer, sum, 20, 22);
    std::printf("format_n: \"%s\" (%d chars)\n", buffer, written);

    // Tags work with print and println as well, including the overload that
    // deduces the buffer size.
    tinylog::println(sum, 1, 2);
    tinylog::println(pair, "answer", 42);

    written = tinylog::format_n(buffer, pair, "pi", 3.5);
    std::printf("format_n: \"%s\" (%d chars)\n", buffer, written);

    // An empty tag is useful when the text is supplied at runtime.
    constexpr auto empty = ""_fmt;
    const int length = tinylog::format_n(buffer, sizeof buffer, empty);
    std::printf("empty tag wrote %d chars\n", length);

    return 0;
}
