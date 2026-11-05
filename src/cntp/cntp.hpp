#pragma once

#include <vector>
#include <tuple>

namespace cntp
{
    /// @brief Minimum cost of a sequence of events that turns u into v (Lemma 3 DP).
    /// @param u Source profile.
    /// @param v Target profile.
    /// @return The minimum cost, or -1 if v can't be reached from u.
    /// @throws std::invalid_argument on invalid or mismatched profiles.
    int lemma3(const std::vector<int> &u, const std::vector<int> &v);

    /// @brief Solves CN3 for u and v with DP-Alg1, in O(nN^10) time.
    /// @param u First leaf profile.
    /// @param v Second leaf profile.
    /// @return The minimum total cost Delta(u, v).
    int alg1(const std::vector<int> &u, const std::vector<int> &v);

    /// @brief Solves CN3 for u and v with DP-Alg2, in O(nN^7) time.
    /// @param u First leaf profile.
    /// @param v Second leaf profile.
    /// @return The minimum total cost Delta(u, v).
    int alg2(const std::vector<int> &u, const std::vector<int> &v);
}
