// Must fail: there is no printf conversion for user-defined types.
#include "tinylog.hpp"

struct point {
    int x;
    int y;
};

int main()
{
    tinylog::print<"{}">(point{1, 2});
}
