#include "util.hpp"

#include <iostream>
#include <random>
#include <stdexcept>

namespace
{
    /// @brief Shared random engine, seeded from std::random_device on first use.
    std::mt19937 &engine()
    {
        static std::mt19937 gen{std::random_device{}()};
        return gen;
    }
}

void util::validate(const std::vector<int> &u)
{
    for (const int &i : u)
    {
        if (i < 0)
        {
            throw std::invalid_argument("CNP has a negative position value");
        }
    }
}

std::vector<std::vector<int>> util::random(const int &k, const int &n, const int &N, const std::optional<unsigned> &seed)
{
    if (k < 1 || n < 1 || N < 1)
    {
        throw std::invalid_argument("k, n and N must be positive");
    }

    if (seed)
    {
        engine().seed(*seed);
    }

    std::vector<std::vector<int>> strands;

    std::uniform_int_distribution<int> dist(1, N);

    for (int i = 0; i < k; ++i)
    {
        std::vector<int> strand;

        for (int j = 0; j < n; ++j)
        {
            strand.push_back(dist(engine()));
        }

        strands.push_back(strand);
    }

    return strands;
}

void util::print(const std::vector<int> &u)
{
    std::cout << '[';

    for (std::size_t idx = 0; idx < u.size(); ++idx)
    {
        if (idx > 0)
        {
            std::cout << ", ";
        }

        std::cout << u[idx];
    }

    std::cout << "]\n";
}