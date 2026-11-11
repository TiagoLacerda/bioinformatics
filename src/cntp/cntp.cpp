#include "cntp.hpp"

#include "../util/util.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace
{
    const int infinity = std::numeric_limits<int>::max() / 4;

    /// @brief Validates both profiles, and that they have the same number of positions.
    /// @param u Source profile.
    /// @param v Target profile.
    /// @throws std::invalid_argument on invalid or mismatched profiles.
    void validate(const std::vector<int> &u, const std::vector<int> &v)
    {
        util::validate(u);
        util::validate(v);

        if (u.size() != v.size())
        {
            throw std::invalid_argument("CNPs must have the same number of positions");
        }
    }

    /// @brief Makes sure no input is large enough to overflow the DP's "infinity".
    /// @param n Number of positions.
    /// @param u Source profile.
    /// @param v Target profile.
    /// @throws std::invalid_argument if n, any position value, or the largest possible cost is too large.
    void sanity(const std::size_t &n, const std::vector<int> &u, const std::vector<int> &v)
    {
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

        // Each DP step adds at most 3N to a cost, so no valid cost can reach infinity if 3Nn is below it.
        const long long N = std::max(u.empty() ? 0 : *std::max_element(u.begin(), u.end()), v.empty() ? 0 : *std::max_element(v.begin(), v.end()));

        if (3 * N * static_cast<long long>(n) >= infinity)
        {
            throw std::invalid_argument("Input too large, costs could overflow");
        }
    }

    /// @brief Lemma 3 preprocessing: drops positions that are 0 in both profiles.
    /// @param u Source profile.
    /// @param v Target profile.
    /// @return Number of remaining positions and the reduced profiles (p, q).
    /// @throws std::invalid_argument on invalid or mismatched profiles.
    std::tuple<int, std::vector<int>, std::vector<int>> precompute_lemma3(const std::vector<int> &u, const std::vector<int> &v)
    {
        validate(u, v);

        std::vector<int> p, q;

        for (std::size_t idx = 0; idx < u.size(); ++idx)
        {
            if (u[idx] == 0 && v[idx] == 0)
            {
                continue;
            }

            p.push_back(u[idx]);
            q.push_back(v[idx]);
        }

        sanity(p.size(), p, q);

        return {static_cast<int>(p.size()), p, q};
    }

    /// @brief Alg1/Alg2 preprocessing (Section 3.1 of Shamir et al.): drops positions where u is 0, and pads both
    /// ends with 1 if the first or last target is 0.
    /// @param u Source profile.
    /// @param v Target profile.
    /// @return Number of remaining positions and the reduced profiles (p, q). The count is -1 if v can't be reached
    /// from u, i.e. some position goes from 0 to a positive value.
    /// @throws std::invalid_argument on invalid or mismatched profiles.
    std::tuple<int, std::vector<int>, std::vector<int>> precompute_shamir(const std::vector<int> &u, const std::vector<int> &v)
    {
        validate(u, v);

        std::vector<int> p, q;

        for (std::size_t idx = 0; idx < u.size(); ++idx)
        {
            if (u[idx] == 0)
            {
                if (v[idx] > 0)
                {
                    return {-1, {}, {}};
                }

                continue;
            }

            p.push_back(u[idx]);
            q.push_back(v[idx]);
        }

        // The first and last targets must be positive. Padding both ends with 1 keeps the distance.
        if (!p.empty() && (q.front() == 0 || q.back() == 0))
        {
            p.insert(p.begin(), 1);
            q.insert(q.begin(), 1);
            p.push_back(1);
            q.push_back(1);
        }

        sanity(p.size(), p, q);

        return {static_cast<int>(p.size()), p, q};
    }
}

int cntp::lemma3(const std::vector<int> &u, const std::vector<int> &v)
{
    auto [n, p, q] = precompute_lemma3(u, v);

    if (n == 0)
    {
        return 0;
    }

    const int N = std::max(*std::max_element(p.begin(), p.end()), *std::max_element(q.begin(), q.end()));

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
        answer = std::min(answer, *std::min_element(row.begin(), row.end()));
    }

    if (answer == infinity)
    {
        return -1;
    }

    return answer;
}

int cntp::alg1(const std::vector<int> &u, const std::vector<int> &v)
{
    auto [n, p, q] = precompute_shamir(u, v);

    if (n < 0)
    {
        return -1;
    }

    if (n == 0)
    {
        return 0;
    }

    const int N = std::max(*std::max_element(p.begin(), p.end()), *std::max_element(q.begin(), q.end()));

    std::vector<int> previous(N + 1, infinity);

    for (int d = std::max(p[0] - q[0], 0); d < p[0]; ++d)
    {
        const int a = q[0] - p[0] + d;

        previous[d] = d + a;
    }

    // j is the last position with a positive target, Q the most deletions a skipped position since then needs.
    int j = 0, Q = 0;

    for (int i = 1; i < n; ++i)
    {
        if (q[i] == 0)
        {
            Q = std::max(Q, p[i]);
            continue;
        }

        std::vector<int> current(N + 1, infinity);

        for (int d = std::max(p[i] - q[i], 0); d < p[i]; ++d)
        {
            const int a = q[i] - p[i] + d;

            for (int d_ = std::max(p[j] - q[j], 0); d_ < p[j]; ++d_)
            {
                const int a_ = q[j] - p[j] + d_;

                current[d] = std::min(current[d], previous[d_] + std::max(d - d_, 0) + std::max(a - a_, 0) + std::max(Q - std::max(d, d_), 0));
            }
        }

        previous = std::move(current);
        j = i;
        Q = 0;
    }

    const int answer = *std::min_element(previous.begin(), previous.end());

    if (answer == infinity)
    {
        return -1;
    }

    return answer;
}

int cntp::alg2(const std::vector<int> &u, const std::vector<int> &v)
{
    auto [n, p, q] = precompute_shamir(u, v);

    if (n < 0)
    {
        return -1;
    }

    if (n == 0)
    {
        return 0;
    }

    // Row j of Alg1 as (base, a_, b_): flat up to a_, slope 1 up to b_, slope 2 after. Starts as a virtual f(d) = 2d.
    // w is the paper's u = s - t, Q the most deletions a skipped position since row j needs.
    int base = 0, a_ = 0, b_ = 0, w_ = 0, Q = 0;

    for (int i = 0; i < n; ++i)
    {
        if (q[i] == 0)
        {
            Q = std::max(Q, p[i]);
            continue;
        }

        const int w = p[i] - q[i];
        const int R = w_ - w;
        const int dmin = std::max(w, 0);
        const int dmax = std::max(p[i] - 1, 0);

        int a, b;

        if (R >= 0)
        {
            if (Q <= a_)
            {
                a = a_ - R;
                b = b_;
            }
            else if (Q <= b_)
            {
                a = Q - R;
                b = b_;
            }
            else
            {
                a = b_ - R;
                b = Q;
            }
        }
        else
        {
            if (Q <= a_)
            {
                a = a_;
                b = b_ - R;
            }
            else if (Q <= b_)
            {
                a = Q;
                b = b_ - R;
            }
            else
            {
                a = std::min(Q, b_ - R);
                b = std::max(Q, b_ - R);
            }
        }

        // base is the row's value at dmin, its minimum.
        base += std::max(Q - a_, 0);

        if (a < dmin && dmin <= b)
        {
            base += dmin - a;
        }
        else if (b < dmin)
        {
            base += 2 * dmin - a - b;
        }

        a_ = std::max(dmin, std::min(a, dmax));
        b_ = std::max(a_, std::min(b, dmax));
        w_ = w;
        Q = 0;
    }

    if (base >= infinity)
    {
        return -1;
    }

    return base;
}
