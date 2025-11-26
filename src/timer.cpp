#include "timer.hpp"

#include <cstdint>
#include <print>
#include <stdexcept>

// Compute the difference between two `timespec`s in nanoseconds
int64_t operator-(const struct timespec& lhs, const struct timespec& rhs) {
    return (int64_t(1'000'000'000) * (lhs.tv_sec - rhs.tv_sec)) +
           (lhs.tv_nsec - rhs.tv_nsec);
}

void Timer::start() {
#ifdef _POSIX_CPUTIME
    assert(clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &m_started_at) == 0);
#else
    m_started_at = clock();
#endif
    m_was_started = true;
}

double Timer::end() const {
    if (!m_was_started) {
        throw std::runtime_error("The timer was never started, nothing to end");
    }

#ifdef _POSIX_CPUTIME
    timespec ended_at = {};
    assert(clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ended_at) == 0);

    double elapsed_ms = 1e-6 * double(ended_at - m_started_at);
#else
    clock_t ended_at = clock();
    double elapsed_ms =
        double(ended_at - m_startedAt) / CLOCKS_PER_SEC * 1000.0;
#endif
    return elapsed_ms;
}
