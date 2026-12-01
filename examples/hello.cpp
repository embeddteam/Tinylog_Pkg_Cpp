// Basic output with tinylog: print, println and field substitution.
#include <tinylog.hpp>

int main()
{
    // println appends a single newline, print does not.
    tinylog::println<"Hello, tinylog!">();

    // `{}` is replaced by the next argument. The conversion is chosen from the
    // argument type at compile time, so no printf-length suffix is needed.
    tinylog::print<"2 + 2 = ">();
    tinylog::println<"{}">(2 + 2);
    tinylog::println<"{} and {}">(-42, 1.5);

    // Literal braces are written by doubling them.
    tinylog::println<"{{braces}} are escaped, 100% literal">();

    // println with no arguments just prints a newline.
    tinylog::println();

    return 0;
}
