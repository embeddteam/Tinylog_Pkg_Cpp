#pragma once

#include <array>
#include <cstddef>
#include <cstdio>
#include <string_view>
#include <type_traits>
#include <utility>

#if defined(__NEWLIB__)
#include <limits>
#endif

namespace tinylog {
namespace detail {

template <std::size_t N>
struct literal {
    char text[N];

    consteval literal(const char (&source)[N])
    {
        for (std::size_t i = 0; i < N; ++i)
            text[i] = source[i];
    }
};

template <class T>
struct printf_arg {
    T value;

    constexpr auto get() const
    {
        if constexpr (std::is_same_v<T, signed char> || std::is_same_v<T, bool>)
            return static_cast<int>(value);
        else if constexpr (std::is_same_v<T, unsigned char>)
            return static_cast<unsigned>(value);
        else
            return value;
    }
};

#if defined(__NEWLIB__)
// nano.specs can be selected at link time. Use a conversion both newlib variants support.
template <class T> requires (std::is_same_v<T, long long> || std::is_same_v<T, unsigned long long>)
struct printf_arg<T> {
    // digits10 + one more digit, an optional sign, and the terminating NUL.
    char text[std::numeric_limits<T>::digits10 + 3];
    std::size_t first = sizeof(text) - 1;

    explicit printf_arg(T value)
    {
        const bool negative = value < 0;
        // Unsigned subtraction also gives the magnitude of the most negative value.
        auto magnitude = static_cast<unsigned long long>(value);
        if (negative)
            magnitude = 0ULL - magnitude;

        text[first] = '\0';
        do {
            text[--first] = static_cast<char>('0' + magnitude % 10);
            magnitude /= 10;
        } while (magnitude);
        if (negative)
            text[--first] = '-';
    }

    const char* get() const { return text + first; }
};
#endif

template <class T> using printf_type = decltype(std::declval<printf_arg<T>>().get());

template <class T> inline constexpr std::string_view conversion{};
template <> inline constexpr std::string_view conversion<char> = "%c";
template <> inline constexpr std::string_view conversion<short> = "%hd";
template <> inline constexpr std::string_view conversion<unsigned short> = "%hu";
template <> inline constexpr std::string_view conversion<int> = "%d";
template <> inline constexpr std::string_view conversion<unsigned int> = "%u";
template <> inline constexpr std::string_view conversion<long> = "%ld";
template <> inline constexpr std::string_view conversion<unsigned long> = "%lu";
template <> inline constexpr std::string_view conversion<long long> = "%lld";
template <> inline constexpr std::string_view conversion<unsigned long long> = "%llu";
template <> inline constexpr std::string_view conversion<float> = "%g";
template <> inline constexpr std::string_view conversion<double> = "%g";
template <> inline constexpr std::string_view conversion<long double> = "%Lg";
template <> inline constexpr std::string_view conversion<char*> = "%s";
template <> inline constexpr std::string_view conversion<const char*> = "%s";

enum class format_error { none, invalid_brace, argument_count, embedded_nul };

struct parse_result {
    std::size_t size;
    format_error error;
};

template <std::size_t N>
consteval parse_result translate(std::string_view input, const std::array<std::string_view, N>& specs,
                                 char* output = nullptr)
{
    std::size_t size = 0;
    auto emit = [&](char c) {
        if (output)
            output[size] = c;
        ++size;
    };

    std::size_t arg = 0;
    for (std::size_t i = 0; i < input.size(); ++i) {
        const char c = input[i];
        if (c == '\0')
            return {size, format_error::embedded_nul};
        if (c == '{' || c == '}') {
            const char next = i + 1 < input.size() ? input[i + 1] : '\0';
            if (c == next) {
                emit(c);
            } else if (c == '{' && next == '}') {
                if (arg == N)
                    return {size, format_error::argument_count};
                for (char spec_char : specs[arg++])
                    emit(spec_char);
            } else {
                return {size, format_error::invalid_brace};
            }
            ++i;
        } else {
            if (c == '%')
                emit('%');
            emit(c);
        }
    }
    return {size, arg == N ? format_error::none : format_error::argument_count};
}

template <literal Format, bool Newline, class... Args>
consteval auto compile_format()
{
    static_assert((!conversion<Args>.empty() && ...), "Unsupported argument type for {}");
    constexpr std::array<std::string_view, sizeof...(Args)> specs{conversion<Args>...};
    constexpr std::string_view input{Format.text, sizeof(Format.text) - 1};

    constexpr auto measured = translate(input, specs);
    static_assert(measured.error != format_error::invalid_brace, "Use {}, {{ or }} in the format string");
    static_assert(measured.error != format_error::argument_count, "Number of {} fields must match arguments");
    static_assert(measured.error != format_error::embedded_nul, "Embedded NUL in format string");

    std::array<char, measured.size + 1 + Newline> output{};
    translate(input, specs, output.data());
    if constexpr (Newline)
        output[measured.size] = '\n';
    return output;
}

template <literal Format, bool Newline, class... Args>
inline constexpr auto compiled_format = compile_format<Format, Newline, Args...>();

template <literal Format>
struct format_tag {};

} // namespace detail

namespace literals {

template <detail::literal Format>
consteval auto operator""_fmt()
{
    return detail::format_tag<Format>{};
}

} // namespace literals

template <detail::literal Format, class... Args>
inline int print(Args... args)
{
    return std::printf(detail::compiled_format<Format, false, detail::printf_type<Args>...>.data(),
                       detail::printf_arg<Args>{args}.get()...);
}

template <detail::literal Format, class... Args>
inline int println(Args... args)
{
    return std::printf(detail::compiled_format<Format, true, detail::printf_type<Args>...>.data(),
                       detail::printf_arg<Args>{args}.get()...);
}

inline int println()
{
    return println<"">();
}

template <detail::literal Format, class... Args>
inline int format_n(char* buffer, std::size_t size, Args... args)
{
    return std::snprintf(buffer, size, detail::compiled_format<Format, false, detail::printf_type<Args>...>.data(),
                         detail::printf_arg<Args>{args}.get()...);
}

template <detail::literal Format, class... Args>
inline int print(detail::format_tag<Format>, Args... args)
{
    return tinylog::print<Format>(args...);
}

template <detail::literal Format, class... Args>
inline int println(detail::format_tag<Format>, Args... args)
{
    return tinylog::println<Format>(args...);
}

template <detail::literal Format, class... Args>
inline int format_n(char* buffer, std::size_t size, detail::format_tag<Format>, Args... args)
{
    return tinylog::format_n<Format>(buffer, size, args...);
}

template <std::size_t N, detail::literal Format, class... Args>
inline int format_n(char (&buffer)[N], detail::format_tag<Format>, Args... args)
{
    return tinylog::format_n<Format>(buffer, N, args...);
}

namespace detail {

// Only the selected operand of ?: is evaluated as a constant expression.
// nullptr lets the other operand have any type, including a runtime argument.
template <bool Selected, class T>
constexpr auto format_address(const T& value)
{
    if constexpr (Selected)
        return &value;
    else
        return nullptr;
}

template <literal Format, class... Args>
inline int macro_format_n(char* buffer, std::size_t size, const auto&, Args... args)
{
    return tinylog::format_n<Format>(buffer, size, args...);
}

template <literal Format, std::size_t N, std::size_t M, class... Args>
inline int macro_format_n(char (&buffer)[N], const char (&)[M], Args... args)
{
    return tinylog::format_n<Format>(buffer, N, args...);
}

} // namespace detail
} // namespace tinylog

using tinylog::literals::operator""_fmt;

#define TINYLOG_PRINT(format, ...) (::tinylog::print<format>(__VA_ARGS__))
#define TINYLOG_PRINTLN(format, ...) (::tinylog::println<format>(__VA_ARGS__))
#define TINYLOG_DETAIL_FIRST(first, ...) first
#define TINYLOG_DETAIL_IS_SIZE(arg) ::std::is_convertible_v<decltype((arg)), ::std::size_t>
#define TINYLOG_DETAIL_FORMAT(first, second) \
    *(TINYLOG_DETAIL_IS_SIZE(first) \
        ? ::tinylog::detail::format_address<TINYLOG_DETAIL_IS_SIZE(first)>(second) \
        : ::tinylog::detail::format_address<!TINYLOG_DETAIL_IS_SIZE(first)>(first))
#define TINYLOG_FORMAT_N(buffer, first, ...) \
    (::tinylog::detail::macro_format_n< \
        TINYLOG_DETAIL_FORMAT(first, TINYLOG_DETAIL_FIRST(__VA_ARGS__ __VA_OPT__(,) "")) \
    >((buffer), (first) __VA_OPT__(,) __VA_ARGS__))
