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

void util::seed(const unsigned &seed)
{
    engine().seed(seed);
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

util::Instance util::random_tree(const int &k, const int &n, const int &m, const double &rho)
{
    if (k < 1 || n < 1 || m < 1)
    {
        throw std::invalid_argument("k, n and m must be positive");
    }

    if (rho < 0 || rho > 1)
    {
        throw std::invalid_argument("rho must be between 0 and 1");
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

std::pair<std::vector<int>, std::vector<int>> util::random_pair(const int &n, const int &N, const int &k)
{
    if (n < 1 || N < 1)
    {
        throw std::invalid_argument("n and N must be positive");
    }

    if (k < 0 || static_cast<long long>(k) > static_cast<long long>(n) * (N - 1))
    {
        throw std::invalid_argument("k must be between 0 and n(N - 1)");
    }

    // delta = v - u is built from m blocks of constant, non-zero height that alternate in sign. Every block then adds
    // twice its height to the total jump size, so the heights must add up to k.
    std::vector<int> delta(n, 0);

    if (k > 0)
    {
        std::uniform_int_distribution<int> blocks((k + N - 2) / (N - 1), std::min(n, k));

        const int m = blocks(engine());

        // Start every height at 1 and hand out the rest one at a time, never above N - 1.
        std::vector<int> heights(m, 1);
        std::uniform_int_distribution<int> block(0, m - 1);

        for (int left = k - m; left > 0;)
        {
            const int b = block(engine());

            if (heights[b] < N - 1)
            {
                ++heights[b];
                --left;
            }
        }

        // m distinct sorted starts, each block ending anywhere before the next one starts.
        std::vector<int> starts(n);

        for (int i = 0; i < n; ++i)
        {
            starts[i] = i;
        }

        std::shuffle(starts.begin(), starts.end(), engine());
        starts.resize(m);
        std::sort(starts.begin(), starts.end());

        std::bernoulli_distribution positive(0.5);

        int sign = positive(engine()) ? 1 : -1;

        for (int b = 0; b < m; ++b)
        {
            const int limit = b + 1 < m ? starts[b + 1] - 1 : n - 1;

            std::uniform_int_distribution<int> end(starts[b], limit);

            const int t = end(engine());

            for (int l = starts[b]; l <= t; ++l)
            {
                delta[l] = sign * heights[b];
            }

            sign = -sign;
        }
    }

    std::vector<int> u(n), v(n);

    for (int i = 0; i < n; ++i)
    {
        std::uniform_int_distribution<int> value(std::max(1, 1 - delta[i]), std::min(N, N - delta[i]));

        u[i] = value(engine());
        v[i] = u[i] + delta[i];
    }

    return {u, v};
}

std::vector<int> util::random_profile(const int &n, const int &N)
{
    if (n < 0 || N <= 0)
    {
        throw std::invalid_argument("n must be non-negative and N positive");
    }

    std::uniform_int_distribution<int> value(0, N);
    std::vector<int> u(n);

    for (int &x : u)
    {
        x = value(engine());
    }

    return u;
}
