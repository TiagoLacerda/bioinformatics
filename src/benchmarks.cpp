#include "cntp/cntp.hpp"
#include "util/util.hpp"

#include <json.hpp>

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

/// @brief Times one call of an algorithm on a pair of profiles.
/// @param algorithm Algorithm to run.
/// @param u Source profile.
/// @param v Target profile.
/// @param k Expected distance, checked against the result.
/// @return Elapsed time in nanoseconds.
/// @throws std::runtime_error if the algorithm doesn't return k.
long long measure(const std::function<int(const std::vector<int> &, const std::vector<int> &)> &algorithm, const std::vector<int> &u, const std::vector<int> &v, const int &k)
{
    const auto start = std::chrono::steady_clock::now();
    const int answer = algorithm(u, v);
    const auto end = std::chrono::steady_clock::now();

    if (answer != k)
    {
        throw std::runtime_error("Algorithm returned " + std::to_string(answer) + " instead of " + std::to_string(k));
    }

    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
}

namespace benchmarks
{
    /// @brief Times lemma3, alg1 and alg2 on pairs at known distance, for n = 64 and each N and k, and saves the
    /// times to output/benchmark_cntp_YYYY_MM_dd_hh_mm.json.
    void cntp();
}

void benchmarks::cntp()
{
    const int n = 64, repeats = 5;
    const unsigned seed = 42;

    const std::vector<std::pair<std::string, std::function<int(const std::vector<int> &, const std::vector<int> &)>>> algorithms = {
        {"lemma3", ::cntp::lemma3},
        {"alg1", ::cntp::alg1},
        {"alg2", ::cntp::alg2},
    };

    util::seed(seed);

    nlohmann::json results = nlohmann::json::array();

    for (const int N : {2, 4, 8, 16, 32, 64})
    {
        for (const int k : {1, 2, 4, 8, 16, 32, 64})
        {
            // No pair of n positions with values in [1, N] can be further apart than n(N - 1).
            if (k > n * (N - 1))
            {
                std::cout << "Skipping N = " << N << ", k = " << k << '\n';
                continue;
            }

            nlohmann::json times;

            for (int r = 0; r < repeats; ++r)
            {
                auto [u, v] = util::random_pair(n, N, k);

                for (const auto &[name, algorithm] : algorithms)
                {
                    times[name].push_back(measure(algorithm, u, v, k));
                }
            }

            results.push_back({{"N", N}, {"k", k}, {"ns", times}});

            std::cout << "N = " << N << ", k = " << k << " done\n";
        }
    }

    const nlohmann::json benchmark = {{"n", n}, {"repeats", repeats}, {"seed", seed}, {"results", results}};

    // Local time, e.g. benchmark_cntp_2026_11_10_14_05.json
    const std::time_t now = std::time(nullptr);

    std::ostringstream name;
    name << "benchmark_cntp_" << std::put_time(std::localtime(&now), "%Y_%m_%d_%H_%M") << ".json";

    std::filesystem::create_directories("output");

    const std::filesystem::path path = std::filesystem::path("output") / name.str();

    std::ofstream file(path);
    file << benchmark.dump(4) << '\n';

    std::cout << "Saved to " << path.string() << '\n';
}

int main()
{
    benchmarks::cntp();

    return 0;
}
