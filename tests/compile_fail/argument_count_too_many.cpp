// Must fail: one field, two arguments.
#include "tinylog.hpp"

int main()
{
    tinylog::print<"{}">(1, 2);
}
