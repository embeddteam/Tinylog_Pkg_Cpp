#pragma once

#include <cstdio>
#include <cstdlib>
#include <string>
#include <utility>

#if defined(_WIN32)
#include <io.h>
#include <process.h>
#else
#include <unistd.h>
#endif

namespace tinylog_test {
namespace detail {

inline int duplicate_descriptor(int descriptor)
{
#if defined(_WIN32)
    return ::_dup(descriptor);
#else
    return ::dup(descriptor);
#endif
}

inline void restore_descriptor(int source, int destination)
{
#if defined(_WIN32)
    ::_dup2(source, destination);
#else
    ::dup2(source, destination);
#endif
}

inline void close_descriptor(int descriptor)
{
#if defined(_WIN32)
    ::_close(descriptor);
#else
    ::close(descriptor);
#endif
}

inline int file_descriptor(std::FILE* file)
{
#if defined(_WIN32)
    return ::_fileno(file);
#else
    return ::fileno(file);
#endif
}

inline unsigned long process_id()
{
#if defined(_WIN32)
    return static_cast<unsigned long>(::_getpid());
#else
    return static_cast<unsigned long>(::getpid());
#endif
}

} // namespace detail

// Redirects the C stdout stream to a temporary file for the lifetime of the object.
// The stream is restored afterwards, so the test harness can keep writing to stderr.
class stdout_capture {
public:
    explicit stdout_capture(std::string path) : path_(std::move(path))
    {
        std::fflush(stdout);
        saved_ = detail::duplicate_descriptor(detail::file_descriptor(stdout));
        if (!std::freopen(path_.c_str(), "wb", stdout)) {
            std::fprintf(stderr, "tinylog_test: cannot redirect stdout to %s\n", path_.c_str());
            std::abort();
        }
    }

    stdout_capture(const stdout_capture&) = delete;
    stdout_capture& operator=(const stdout_capture&) = delete;

    ~stdout_capture()
    {
        std::fflush(stdout);
        if (saved_ >= 0) {
            detail::restore_descriptor(saved_, detail::file_descriptor(stdout));
            detail::close_descriptor(saved_);
        }
        std::remove(path_.c_str());
    }

    std::string content() const
    {
        std::fflush(stdout);
        std::FILE* file = std::fopen(path_.c_str(), "rb");
        if (!file)
            return {};
        std::string result;
        char buffer[256];
        std::size_t count = 0;
        while ((count = std::fread(buffer, 1, sizeof buffer, file)) != 0)
            result.append(buffer, count);
        std::fclose(file);
        return result;
    }

private:
    std::string path_;
    int saved_ = -1;
};

template <class Function>
std::string capture_output(Function&& function)
{
    static int counter = 0;
    const std::string path = "tinylog_capture_" + std::to_string(detail::process_id()) + "_" +
                             std::to_string(++counter) + ".txt";
    stdout_capture capture{path};
    function();
    return capture.content();
}

} // namespace tinylog_test
