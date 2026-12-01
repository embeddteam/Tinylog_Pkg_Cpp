// Must fail: a lone brace is not a valid field or escape.
#include "tinylog.hpp"

int main()
{
    tinylog::print<"{">();
    tinylog::print<"}">();
}
