// The macro front end: TINYLOG_PRINT, TINYLOG_PRINTLN and TINYLOG_FORMAT_N.
#include <tinylog.hpp>

#include <cstdio>

int main()
{
    // The format string is the first macro argument, so it can be a plain
    // string literal without extra template syntax.
    TINYLOG_PRINT("Hello from a macro");
    TINYLOG_PRINTLN(" and a newline");

    TINYLOG_PRINTLN("{} + {} = {}", 40, 2, 40 + 2);
    TINYLOG_PRINTLN("escaped braces: {{}}");

    // TINYLOG_FORMAT_N accepts either a pointer with an explicit size...
    char buffer[64]{};
    int written = TINYLOG_FORMAT_N(buffer, sizeof buffer, "{} * {} = {}", 6, 7, 6 * 7);
    std::printf("pointer: \"%s\" (%d chars)\n", buffer, written);

    // ...or an array, whose size is deduced automatically.
    written = TINYLOG_FORMAT_N(buffer, "answer = {}", 42);
    std::printf("array:   \"%s\" (%d chars)\n", buffer, written);

    return 0;
}
