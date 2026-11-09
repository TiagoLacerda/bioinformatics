#include "util.hpp"

#include <algorithm>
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

    /// @brief Applies between 1 and m random events to a profile.
    /// @param y Profile of the parent vertex.
    /// @param m Maximum number of events.
    /// @param rho Probability of an event being an amplification.
    /// @return Profile of the child vertex.
    std::vector<int> mutate(std::vector<int> y, const int &m, const double &rho)
    {
        std::uniform_int_distribution<int> events(1, m);
        std::uniform_int_distribution<int> position(0, static_cast<int>(y.size()) - 1);
        std::bernoulli_distribution amplification(rho);

        const int d = events(engine());

        for (int i = 0; i < d; ++i)
        {
            int s, t;

            // Redrawing until s <= t makes every interval equally likely.
            do
            {
                s = position(engine());
                t = position(engine());
            } while (s > t);

            const int b = amplification(engine()) ? 1 : -1;

            for (int l = s; l <= t; ++l)
            {
                if (y[l] != 0)
                {
                    y[l] = std::max(y[l] + b, 0);
                }
            }
        }

        return y;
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

util::Instance util::simulate(const int &k, const int &n, const int &m, const double &rho, const std::optional<unsigned> &seed)
{
    if (k < 1 || n < 1 || m < 1)
    {
        throw std::invalid_argument("k, n and m must be positive");
    }

    if (rho < 0 || rho > 1)
    {
        throw std::invalid_argument("rho must be between 0 and 1");
    }

    if (seed)
    {
        engine().seed(*seed);
    }

    std::vector<std::vector<int>> leaves = {std::vector<int>(n, 2)};

    // Splitting a random leaf until there are k of them yields a random full binary tree.
    while (static_cast<int>(leaves.size()) < k)
    {
        std::uniform_int_distribution<std::size_t> dist(0, leaves.size() - 1);

        const std::size_t idx = dist(engine());
        const std::vector<int> parent = leaves[idx];

        leaves[idx] = mutate(parent, m, rho);
        leaves.push_back(mutate(parent, m, rho));
    }

    return {k, n, m, rho, leaves};
}

std::vector<util::Instance> util::dataset(const std::optional<unsigned> &seed)
{
    if (seed)
    {
        engine().seed(*seed);
    }

    std::vector<Instance> instances;

    for (const int k : {4, 6, 8})
    {
        for (const int n : {5, 10, 15, 20, 30, 40})
        {
            for (const int m : {1, 2, 3})
            {
                for (const double rho : {0.2, 0.4})
                {
                    for (int i = 0; i < 3; ++i)
                    {
                        instances.push_back(simulate(k, n, m, rho));
                    }
                }
            }
        }
    }

    return instances;
}