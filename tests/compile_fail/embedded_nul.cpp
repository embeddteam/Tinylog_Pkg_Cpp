// Must fail: the format literal contains an embedded NUL byte.
#include "tinylog.hpp"

int main()
{
    tinylog::print<"a\0b">();
}
