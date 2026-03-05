#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <print>
#include <random>
#include <thread>

namespace {
inline int64_t count_points(std::minstd_rand& rng, int64_t n) {
    int64_t n_inside = 0;
    std::uniform_real_distribution<double> distribution(0, 1.0);

    for (int64_t i = 0; i < n; ++i) {
        double x = distribution(rng);
        double y = distribution(rng);

        if (std::sqrt((x * x) + (y * y)) <= 1.0) {
            n_inside++;
        }
    }

    return n_inside;
}

struct ThreadResult {
    int64_t n_inside;
    std::chrono::duration<double, std::milli> took_ms;
};

void thread_worker(int64_t iters, ThreadResult& result_ref) {
    std::random_device rd;
    std::minstd_rand rng(rd());

    const auto start = std::chrono::steady_clock::now();
    result_ref.n_inside = count_points(rng, iters);
    const auto end = std::chrono::steady_clock::now();

    result_ref.took_ms = end - start;
}

/*
 * Multithreaded pi approximation function.
 */
std::pair<double, std::chrono::duration<double, std::milli>>
approximate_pi(int64_t n, size_t thread_count) {
    std::vector<std::thread> threads;
    std::vector<ThreadResult> results;
    threads.reserve(thread_count);
    results.resize(thread_count);

    int64_t per_thread_points = n / static_cast<int64_t>(thread_count);

    const auto start = std::chrono::steady_clock::now();
    for (size_t i = 0; i < thread_count; ++i) {
        std::thread new_thread(thread_worker, per_thread_points,
                               std::ref(results[i]));

        threads.push_back(std::move(new_thread));
    }

    for (auto& thread : threads) {
        thread.join();
    }

    int64_t remaining_points = n % static_cast<int64_t>(thread_count);
    if (remaining_points > 0) {
        size_t old_size = results.size();
        results.resize(old_size + 1);
        thread_worker(remaining_points, std::ref(results.at(old_size)));
    }

    const auto end = std::chrono::steady_clock::now();
    const std::chrono::duration<double, std::milli> elapsed_millis =
        end - start;

    int64_t total_n_inside = 0;
    for (const auto& result : results) {
        total_n_inside += result.n_inside;
    }

    const double pi_approx =
        (4.0 * static_cast<double>(total_n_inside)) / static_cast<double>(n);
    return {pi_approx, elapsed_millis};
}
} // namespace

const auto ITERS = std::to_array<int64_t>({
    100'000,
    100'000'000,
    1'000'000'000,
    10'000'000'000,
});

const auto cpu_count = std::thread::hardware_concurrency();
const char* const CSV_HEADER = "pi_approx,n,took_ms,thread_count,abs_err";

int main() {
    std::ofstream file_stream{std::filesystem::path("output.csv")};
    file_stream << CSV_HEADER << '\n';

    for (size_t concurrency = 2; concurrency <= cpu_count; concurrency += 2) {
        for (const auto n : ITERS) {
            auto result_pair = approximate_pi(n, concurrency);
            double pi_approx = result_pair.first;
            double took_ms = result_pair.second.count();

            std::println(file_stream, "{:.10f},{},{:.2f},{},{:.10f}", pi_approx,
                         n, took_ms, concurrency, std::abs(std::numbers::pi - pi_approx));
            file_stream.flush();
        }
    }
}
