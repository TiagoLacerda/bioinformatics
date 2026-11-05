#include "cntp.hpp"

#include "../util/util.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

/// @brief Validates the profiles and drops positions that are 0 in both.
/// @param u Source profile.
/// @param v Target profile.
/// @return Number of remaining positions and the reduced profiles (p, q).
std::tuple<int, std::vector<int>, std::vector<int>> precompute(const std::vector<int> &u, const std::vector<int> &v)
{
    util::validate(u);
    util::validate(v);

    if (u.size() != v.size())
    {
        throw std::invalid_argument("CNPs must have the same number of positions");
    }

    auto n = u.size();
    std::vector<int> p, q;

    for (std::size_t idx = 0; idx < u.size(); ++idx)
    {
        if (u[idx] == 0 && v[idx] == 0)
        {
            --n;
            continue;
        }

        p.push_back(u[idx]);
        q.push_back(v[idx]);
    }

    return {static_cast<int>(n), p, q};
}

/// @brief Makes sure no input is large enough to overflow the DP's "infinity".
/// @param n Number of positions.
/// @param u Source profile.
/// @param v Target profile.
/// @throws std::invalid_argument if n or any position value is too large.
void sanity(const std::size_t &n, const std::vector<int> &u, const std::vector<int> &v)
{
    const int infinity = std::numeric_limits<int>::max() / 4;

    if (n >= infinity)
    {
        throw std::invalid_argument("Too many positions");
    }

    for (const int &i : u)
    {
        if (i >= infinity)
        {
            throw std::invalid_argument("Position value in u is too large");
        }
    }

    for (const int &i : v)
    {
        if (i >= infinity)
        {
            throw std::invalid_argument("Position value in v is too large");
        }
    }
}

int cntp::lemma3(const std::vector<int> &u, const std::vector<int> &v)
{
    auto [n, p, q] = precompute(u, v);

    if (n == 0)
    {
        return 0;
    }

    sanity(n, p, q);

    const int N = std::max(*std::max_element(p.begin(), p.end()), *std::max_element(q.begin(), q.end()));
    const int infinity = std::numeric_limits<int>::max() / 4;

    std::vector<std::vector<int>> previous(N + 1, std::vector<int>(N + 1, infinity));

    for (int i = 0; i < n; ++i)
    {
        std::vector<std::vector<int>> current(N + 1, std::vector<int>(N + 1, infinity));

        for (int d = 0; d < N + 1; ++d)
        {
            for (int a = 0; a < N + 1; ++a)
            {

                if (q[i] > 0 && (d >= p[i] || q[i] != p[i] - d + a))
                {
                    continue;
                }
                else if (q[i] == 0 && d < p[i])
                {
                    continue;
                }
                else if (i == 0)
                {
                    current[d][a] = d + a;
                }
                else
                {
                    for (int d_ = 0; d_ < N + 1; ++d_)
                    {
                        for (int a_ = 0; a_ < N + 1; ++a_)
                        {
                            current[d][a] = std::min(current[d][a], previous[d_][a_] + std::max(d - d_, 0) + std::max(a - a_, 0));
                        }
                    }
                }
            }
        }

        previous = std::move(current);
    }

    int answer = infinity;

    for (const auto &row : previous)
    {
        for (const int cost : row)
        {
            answer = std::min(answer, cost);
        }
    }

    if (answer == infinity)
    {
        return -1;
    }

    return answer;
}
