#include <cmath>
#include <print>
#include <random>

#include "timer.hpp"

const double RADIUS = 1.0;

namespace {
inline double appoximate_pi(std::mt19937& rng, size_t points) {
    size_t inside = 0;
    std::uniform_real_distribution<double> distribution(0, RADIUS);
    for (size_t i = 0; i < points; ++i) {
        double x = distribution(rng);
        double y = distribution(rng);
        double distance = std::sqrt((x * x) + (y * y));
        if (distance <= RADIUS) {
            inside++;
        }
    }

    double approx = 4 * ((double)(inside) / (double)(points));
    return approx;
}
} // namespace

const size_t ITERS = 100'000'000;

int main() {
    std::random_device rd;
    std::mt19937 rng(rd());

    Timer timer;
    timer.start();
    double approximated = appoximate_pi(rng, ITERS);
    double took_ms = timer.end();
    std::println("The approximated value of PI with {} points is {} in {:.2f} "
                 "ms of CPU time",
                 ITERS, approximated, took_ms);
}
