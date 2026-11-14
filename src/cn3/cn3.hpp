#pragma once

#include <vector>

namespace cn3
{
    /// @brief Minimum of dist(m, u) + dist(m, v) over parent profiles m, in O(nN^10) time and O(N^5) space (DP-Alg1 of
    /// El-Kebir et al.). L is n x (N+1)^5: L[i][m][du][au][dv][av] is the minimum cost of turning m[0..i] into u[0..i]
    /// and v[0..i], with m[i] = m, du/au deletions/amplifications covering position i towards u, and dv/av towards v.
    /// Only two layers are kept.
    /// @return The minimum cost.
    /// @throws std::invalid_argument on invalid, mismatched or too large profiles.
    int dp_alg1(const std::vector<int> &u, const std::vector<int> &v);

    /// @brief Minimum of dist(m, u) + dist(m, v) over parent profiles m, in O(nN^7) time and O(N^4) space (DP-Alg2 of
    /// El-Kebir et al.). Same table as DP-Alg1, but au (resp. av) is only stored where u[i] = 0 (resp. v[i] = 0), since
    /// it is fixed to u[i] - m + du otherwise, and entries after a 0 position are computed in O(N^2) (Lemmas 6 and 7).
    /// Only two layers are kept.
    /// @return The minimum cost.
    /// @throws std::invalid_argument on invalid, mismatched or too large profiles.
    int dp_alg2(const std::vector<int> &u, const std::vector<int> &v);
}
