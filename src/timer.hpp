#pragma once

#include <cassert>
#include <cstdint>
#include <ctime>

#ifdef __unix__
#include <unistd.h>
#endif

int64_t operator-(const struct timespec& lhs, const struct timespec& rhs);

// Measure CPU time
struct Timer {
public:
    Timer() = default;

    // Mark the beginning of the timeframe
    void start();

    // Return the amount of milliseconds in CPU time that has passed since
    // `start()` was invoked
    double end() const;

private:
    bool m_was_started = false;

#ifdef _POSIX_CPUTIME
    timespec m_started_at = {};
#else
    clock_t m_started_at = 0;
#endif
};
