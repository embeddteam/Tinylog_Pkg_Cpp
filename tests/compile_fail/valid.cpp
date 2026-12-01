#include "tinylog.hpp"

int main()
{
    char buffer[32];
    const int written = tinylog::format_n<"{}">(buffer, sizeof buffer, 1);
    return written == 1 ? 0 : 1;
}
