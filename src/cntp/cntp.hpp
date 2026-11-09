#pragma once

#include <vector>
#include <tuple>

namespace cntp
{
    /// @brief Minimum cost of a sequence of events that turns u into v, in O(nN^4) time and O(N^2) space (Lemma 3 DP).
    /// G is n x (N+1) x (N+1): G[i][d][a] is the minimum cost of turning u[0..i] into v[0..i] with exactly d deletions
    /// and a amplifications covering position i. Only two layers are kept.
    /// @param u Source profile.
    /// @param v Target profile.
    /// @return The minimum cost, or -1 if v can't be reached from u.
    /// @throws std::invalid_argument on invalid or mismatched profiles.
    int lemma3(const std::vector<int> &u, const std::vector<int> &v);

    /// @brief Minimum cost of a sequence of events that turns u into v, in O(nN^2) time and O(N) space (Alg1 of Shamir et al.).
    /// M is n x (N+1), with rows only for positions where v > 0: M[i][d] is the minimum cost of turning u[0..i] into
    /// v[0..i] with exactly d deletions covering position i (amplifications are then fixed to d - u[i] + v[i]).
    /// Only two rows are kept.
    /// @param u Source profile.
    /// @param v Target profile.
    /// @return The minimum cost, or -1 if v can't be reached from u.
    /// @throws std::invalid_argument on invalid or mismatched profiles.
    int alg1(const std::vector<int> &u, const std::vector<int> &v);

    /// @brief Minimum cost of a sequence of events that turns u into v, in O(n) time and O(1) space (Alg2 of Shamir et al.).
    /// Same rows as Alg1, but each row M[i][.] is kept as a piecewise-linear function of d with a constant-size
    /// description, so no table is stored.
    /// @param u Source profile.
    /// @param v Target profile.
    /// @return The minimum cost, or -1 if v can't be reached from u.
    /// @throws std::invalid_argument on invalid or mismatched profiles.
    int alg2(const std::vector<int> &u, const std::vector<int> &v);
}
