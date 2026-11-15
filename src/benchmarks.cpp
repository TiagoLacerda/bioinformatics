#include "cn3/cn3.hpp"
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
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

/// @brief Times one call of an algorithm on a pair of profiles.
/// @param expected Expected result, checked against the algorithm's.
/// @return Elapsed time in nanoseconds.
/// @throws std::runtime_error if the algorithm doesn't return the expected result.
long long measure(const std::function<int(const std::vector<int> &, const std::vector<int> &)> &algorithm, const std::vector<int> &u, const std::vector<int> &v, const int &expected)
{
    const auto start = std::chrono::steady_clock::now();
    const int answer = algorithm(u, v);
    const auto end = std::chrono::steady_clock::now();

    if (answer != expected)
    {
        throw std::runtime_error("Algorithm returned " + std::to_string(answer) + " instead of " + std::to_string(expected));
    }

    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
}

/// @brief Saves a benchmark to output/benchmark_<name>_YYYY_MM_dd_hh_mm.json.
void save(const nlohmann::json &benchmark, const std::string &name)
{
    const std::time_t now = std::time(nullptr);

    std::ostringstream file_name;
    file_name << "benchmark_" << name << "_" << std::put_time(std::localtime(&now), "%Y_%m_%d_%H_%M") << ".json";

    std::filesystem::create_directories("output");

    const std::filesystem::path path = std::filesystem::path("output") / file_name.str();

    std::ofstream file(path);
    file << benchmark.dump(4) << '\n';

    std::cout << "Saved to " << path.string() << '\n';
}

namespace benchmarks
{
    /// @brief Times lemma3, alg1 and alg2 on pairs at known distance, for n = 64 and each N and k, and saves the
    /// times to output/benchmark_cntp_YYYY_MM_dd_hh_mm.json.
    void cntp();

    /// @brief Recreates Fig. S1 of El-Kebir et al.: times dp_alg1 and dp_alg2 on uniformly random
    /// profiles for each n and N, and saves the times to output/benchmark_cn3_YYYY_MM_dd_hh_mm.json.
    void cn3();
}

void benchmarks::cntp()
{
    const int n = 64, repeats = 10;
    const unsigned seed = 42;

    const std::vector<std::pair<std::string, std::function<int(const std::vector<int> &, const std::vector<int> &)>>> algorithms = {
        {"lemma3", ::cntp::lemma3},
        {"alg1", ::cntp::alg1},
        {"alg2", ::cntp::alg2},
    };

    util::seed(seed);

    nlohmann::json results = nlohmann::json::array();

    for (const int N : {2, 4, 8, 16, 32, 64, 128, 256})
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

    save({{"n", n}, {"repeats", repeats}, {"seed", seed}, {"results", results}}, "cntp");
}

void benchmarks::cn3()
{
    const int repeats = 5;
    const unsigned seed = 42;

    util::seed(seed);

    nlohmann::json results = nlohmann::json::array();

    for (const int N : {2, 3, 4, 5, 6, 7, 8})
    {
        for (const int n : {25, 50, 75, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000})
        {
            nlohmann::json times;

            for (int r = 0; r < repeats; ++r)
            {
                const std::vector<int> u = util::random_profile(n, N), v = util::random_profile(n, N);

                // Untimed reference run, which also warms the cache for both timed runs.
                const int cost = ::cn3::dp_alg2(u, v);

                // Alternate which algorithm runs first, so neither is always favored by the order.
                if (r % 2 == 0)
                {
                    times["dp_alg1"].push_back(measure(::cn3::dp_alg1, u, v, cost));
                    times["dp_alg2"].push_back(measure(::cn3::dp_alg2, u, v, cost));
                }
                else
                {
                    times["dp_alg2"].push_back(measure(::cn3::dp_alg2, u, v, cost));
                    times["dp_alg1"].push_back(measure(::cn3::dp_alg1, u, v, cost));
                }
            }

            results.push_back({{"N", N}, {"n", n}, {"ns", times}});

            std::cout << "N = " << N << ", n = " << n << " done\n";
        }
    }

    save({{"repeats", repeats}, {"seed", seed}, {"results", results}}, "cn3");
}

int main(int argc, char *argv[])
{
    const std::string which = argc > 1 ? argv[1] : "all";

    if (which == "cntp" || which == "all")
    {
        benchmarks::cntp();
    }

    if (which == "cn3" || which == "all")
    {
        benchmarks::cn3();
    }

    return 0;
}
