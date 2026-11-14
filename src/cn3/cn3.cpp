#include "cn3.hpp"

#include "../util/util.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace
{
    const int infinity = std::numeric_limits<int>::max() / 4;

    /// @brief Validates both profiles, and that they have the same number of positions.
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

    /// @brief Makes sure no input is large enough to overflow the DP's "infinity", or its layers' size.
    /// @param dimensions Number of dimensions of size N + 1 in each DP layer.
    /// @throws std::invalid_argument if n, any position value, the largest possible cost or a layer is too large.
    void sanity(const std::size_t &n, const std::vector<int> &u, const std::vector<int> &v, const int &dimensions)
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

        // Each DP step adds at most 4N to a cost, so no valid cost can reach infinity if 4Nn is below it.
        const long long N = std::max(u.empty() ? 0 : *std::max_element(u.begin(), u.end()), v.empty() ? 0 : *std::max_element(v.begin(), v.end()));

        if (4 * N * static_cast<long long>(n) >= infinity)
        {
            throw std::invalid_argument("Input too large, costs could overflow");
        }

        // Two layers of (N + 1)^dimensions entries are kept at once.
        const std::size_t limit = std::vector<int>().max_size() / 2;
        std::size_t entries = 1;

        for (int k = 0; k < dimensions; ++k)
        {
            if (entries > limit / static_cast<std::size_t>(N + 1))
            {
                throw std::invalid_argument("Input too large, DP table can't be allocated");
            }

            entries *= static_cast<std::size_t>(N + 1);
        }
    }

    /// @brief Lemma 1: drops positions that are 0 in both profiles, since m is then 0 there at no cost.
    /// @return The reduced profiles.
    std::tuple<std::vector<int>, std::vector<int>> lemma1(const std::vector<int> &u, const std::vector<int> &v)
    {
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

        return {p, q};
    }

    /// @brief DP-Alg1 preprocessing: validation, Lemma 1, and a sanity check for layers of (N + 1)^5 entries.
    /// @return Number of remaining positions and the reduced profiles (p, q).
    /// @throws std::invalid_argument on invalid, mismatched or too large profiles.
    std::tuple<int, std::vector<int>, std::vector<int>> precompute_alg1(const std::vector<int> &u, const std::vector<int> &v)
    {
        validate(u, v);

        auto [p, q] = lemma1(u, v);

        sanity(p.size(), p, q, 5);

        return {static_cast<int>(p.size()), p, q};
    }

    /// @brief DP-Alg2 preprocessing: validation, Lemma 1, and a sanity check for layers of (N + 1)^4 entries. Unlike
    /// in DP-Alg1, Lemma 1 is required here: Lemmas 6 and 7 assume no position is 0 in both profiles.
    /// @return Number of remaining positions and the reduced profiles (p, q).
    /// @throws std::invalid_argument on invalid, mismatched or too large profiles.
    std::tuple<int, std::vector<int>, std::vector<int>> precompute_alg2(const std::vector<int> &u, const std::vector<int> &v)
    {
        validate(u, v);

        auto [p, q] = lemma1(u, v);

        sanity(p.size(), p, q, 4);

        return {static_cast<int>(p.size()), p, q};
    }
}

int cn3::dp_alg1(const std::vector<int> &u, const std::vector<int> &v)
{
    auto [n, p, q] = precompute_alg1(u, v);

    if (n == 0)
    {
        return 0;
    }

    const int N = std::max(*std::max_element(p.begin(), p.end()), *std::max_element(q.begin(), q.end()));
    const std::size_t S = N + 1;

    auto index = [S](int m, int du, int au, int dv, int av)
    {
        return (((m * S + du) * S + au) * S + dv) * S + av;
    };

    std::vector<int> previous(S * S * S * S * S, infinity);

    for (int i = 0; i < n; ++i)
    {
        std::vector<int> current(S * S * S * S * S, infinity);

        for (int m = 0; m < N + 1; ++m)
        {
            for (int du = 0; du < N + 1; ++du)
            {
                for (int au = 0; au < N + 1; ++au)
                {
                    for (int dv = 0; dv < N + 1; ++dv)
                    {
                        for (int av = 0; av < N + 1; ++av)
                        {
                            int &entry = current[index(m, du, au, dv, av)];

                            if (p[i] > 0 && (du >= m || p[i] != m - du + au))
                            {
                                continue;
                            }
                            else if (q[i] > 0 && (dv >= m || q[i] != m - dv + av))
                            {
                                continue;
                            }
                            else if (p[i] == 0 && du < m)
                            {
                                continue;
                            }
                            else if (q[i] == 0 && dv < m)
                            {
                                continue;
                            }
                            else if (i == 0)
                            {
                                entry = du + au + dv + av;
                                continue;
                            }

                            for (int m_ = 0; m_ < N + 1; ++m_)
                            {
                                for (int du_ = 0; du_ < N + 1; ++du_)
                                {
                                    for (int au_ = 0; au_ < N + 1; ++au_)
                                    {
                                        for (int dv_ = 0; dv_ < N + 1; ++dv_)
                                        {
                                            for (int av_ = 0; av_ < N + 1; ++av_)
                                            {
                                                entry = std::min(entry, previous[index(m_, du_, au_, dv_, av_)] + std::max(du - du_, 0) + std::max(au - au_, 0) + std::max(dv - dv_, 0) + std::max(av - av_, 0));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        previous = std::move(current);
    }

    return *std::min_element(previous.begin(), previous.end());
}

int cn3::dp_alg2(const std::vector<int> &u, const std::vector<int> &v)
{
    auto [n, p, q] = precompute_alg2(u, v);

    if (n == 0)
    {
        return 0;
    }

    const int N = std::max(*std::max_element(p.begin(), p.end()), *std::max_element(q.begin(), q.end()));
    const std::size_t S = N + 1;

    // The 4th dimension holds au where p[i] = 0, av where q[i] = 0, and nothing otherwise (Lemma 1: never both).
    auto index = [S](int m, int du, int dv, int free)
    {
        return ((m * S + du) * S + dv) * S + free;
    };

    auto in_range = [N](int value)
    {
        return 0 <= value && value <= N;
    };

    std::vector<int> previous(S * S * S * S, infinity);

    for (int i = 0; i < n; ++i)
    {
        std::vector<int> current(S * S * S * S, infinity);

        for (int m = 0; m < N + 1; ++m)
        {
            for (int du = 0; du < N + 1; ++du)
            {
                for (int dv = 0; dv < N + 1; ++dv)
                {
                    if ((p[i] > 0 && du >= m) || (p[i] == 0 && du < m) || (q[i] > 0 && dv >= m) || (q[i] == 0 && dv < m))
                    {
                        continue;
                    }

                    // au (resp. av) is fixed where p[i] > 0 (resp. q[i] > 0), and free in [0, N] otherwise.
                    const int au_min = p[i] > 0 ? p[i] - m + du : 0, au_max = p[i] > 0 ? au_min : N;
                    const int av_min = q[i] > 0 ? q[i] - m + dv : 0, av_max = q[i] > 0 ? av_min : N;

                    for (int au = std::max(au_min, 0); au <= std::min(au_max, N); ++au)
                    {
                        for (int av = std::max(av_min, 0); av <= std::min(av_max, N); ++av)
                        {
                            int &entry = current[index(m, du, dv, p[i] == 0 ? au : (q[i] == 0 ? av : 0))];

                            if (i == 0)
                            {
                                entry = du + au + dv + av;
                                continue;
                            }

                            const int j = i - 1;

                            if (p[j] > 0 && q[j] > 0)
                            {
                                for (int m_ = 0; m_ < N + 1; ++m_)
                                {
                                    for (int du_ = 0; du_ < N + 1; ++du_)
                                    {
                                        for (int dv_ = 0; dv_ < N + 1; ++dv_)
                                        {
                                            const int au_ = p[j] - m_ + du_, av_ = q[j] - m_ + dv_;

                                            if (!in_range(au_) || !in_range(av_))
                                            {
                                                continue;
                                            }

                                            entry = std::min(entry, previous[index(m_, du_, dv_, 0)] + std::max(du - du_, 0) + std::max(au - au_, 0) + std::max(dv - dv_, 0) + std::max(av - av_, 0));
                                        }
                                    }
                                }
                            }
                            else if (p[j] == 0)
                            {
                                // Lemma 6: du_ = max(du, m_) and au_ = au, so neither adds to the cost.
                                for (int m_ = 0; m_ < N + 1; ++m_)
                                {
                                    for (int dv_ = 0; dv_ < N + 1; ++dv_)
                                    {
                                        const int du_ = std::max(du, m_), av_ = q[j] - m_ + dv_;

                                        if (!in_range(av_))
                                        {
                                            continue;
                                        }

                                        entry = std::min(entry, previous[index(m_, du_, dv_, au)] + std::max(dv - dv_, 0) + std::max(av - av_, 0));
                                    }
                                }
                            }
                            else
                            {
                                // Lemma 7: dv_ = max(dv, m_) and av_ = av, so neither adds to the cost.
                                for (int m_ = 0; m_ < N + 1; ++m_)
                                {
                                    for (int du_ = 0; du_ < N + 1; ++du_)
                                    {
                                        const int dv_ = std::max(dv, m_), au_ = p[j] - m_ + du_;

                                        if (!in_range(au_))
                                        {
                                            continue;
                                        }

                                        entry = std::min(entry, previous[index(m_, du_, dv_, av)] + std::max(du - du_, 0) + std::max(au - au_, 0));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        previous = std::move(current);
    }

    return *std::min_element(previous.begin(), previous.end());
}
