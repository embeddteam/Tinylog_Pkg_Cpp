// Formatting into a buffer with tinylog::format_n.
#include <tinylog.hpp>

#include <cstdio>

int main()
{
    char buffer[64]{};

    // The size overload behaves like snprintf: the return value is the number of
    // characters the full result needs, even when the output was truncated.
    const int written = tinylog::format_n<"{} + {} = {}">(buffer, sizeof buffer, 20, 22, 20 + 22);
    std::printf("buffer: \"%s\" (%d chars)\n", buffer, written);

    tinylog::format_n<"pi is about {}">(buffer, sizeof buffer, 3.14159);
    std::printf("buffer: \"%s\"\n", buffer);

    // With a `_fmt` tag the array overload deduces the buffer size, so sizeof is
    // not repeated (see fmt_literal.cpp for more on reusable tags).
    tinylog::format_n(buffer, "{} * {} = {}"_fmt, 6, 7, 6 * 7);
    std::printf("buffer: \"%s\"\n", buffer);

    // A null buffer with a zero size measures the required length.
    const int needed = tinylog::format_n<"{} and {}">(nullptr, 0, 12345, "text");
    std::printf("needed: %d chars\n", needed);

    // Truncation follows snprintf semantics and always leaves a NUL terminator.
    char small[8]{};
    tinylog::format_n<"truncated output">(small, sizeof small);
    std::printf("small: \"%s\"\n", small);

    return 0;
}
