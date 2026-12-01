// Must fail: two fields, one argument.
#include "tinylog.hpp"

int main()
{
    tinylog::print<"{} {}">(1);
}
