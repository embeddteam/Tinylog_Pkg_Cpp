#include "tinylog.hpp"

#include <array>
#include <cstddef>
#include <string_view>

namespace {

template <class T, std::size_t N>
constexpr std::string_view view_of(const std::array<T, N>& value)
{
    return {value.data(), N - 1}; // drop the terminating NUL
}

// Empty format strings still produce a NUL-terminated buffer.
constexpr auto empty = tinylog::detail::compiled_format<"", false>;
static_assert(empty.size() == 1);
static_assert(empty[0] == '\0');
static_assert(view_of(empty) == "");

// Plain text is copied verbatim.
constexpr auto text = tinylog::detail::compiled_format<"hello", false>;
static_assert(text.size() == 6);
static_assert(view_of(text) == "hello");

// One field per argument, using the matching printf conversion.
constexpr auto integer = tinylog::detail::compiled_format<"{}", false, int>;
static_assert(view_of(integer) == "%d");

constexpr auto all_conversions = tinylog::detail::compiled_format<
    "{} {} {} {} {} {} {} {} {} {} {} {} {} {}", false, char, short, unsigned short, int, unsigned,
    long, unsigned long, long long, unsigned long long, float, double, long double, char*,
    const char*>;
static_assert(view_of(all_conversions) == "%c %hd %hu %d %u %ld %lu %lld %llu %g %g %Lg %s %s");

// Braces are escaped and fields are replaced.
constexpr auto escaped_braces = tinylog::detail::compiled_format<"{{}}", false>;
static_assert(view_of(escaped_braces) == "{}");

constexpr auto braced_field = tinylog::detail::compiled_format<"{{{}}}", false, int>;
static_assert(view_of(braced_field) == "{%d}");

// Literal percent signs must be doubled for printf.
constexpr auto percent = tinylog::detail::compiled_format<"100%", false>;
static_assert(view_of(percent) == "100%%");

// println appends exactly one newline.
constexpr auto newline = tinylog::detail::compiled_format<"x", true>;
static_assert(newline.size() == 3);
static_assert(view_of(newline) == "x\n");

constexpr auto empty_newline = tinylog::detail::compiled_format<"", true>;
static_assert(empty_newline.size() == 2);
static_assert(view_of(empty_newline) == "\n");

// A longer combined format.
constexpr auto combined = tinylog::detail::compiled_format<"{{ {} }} = {}%", false, int, double>;
static_assert(view_of(combined) == "{ %d } = %g%%");

} // namespace

int main()
{
    return 0;
}
