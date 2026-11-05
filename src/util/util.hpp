#pragma once

#include <optional>
#include <vector>

namespace util
{
    /// @brief Checks whether an integer vector is a valid Copy-Number Profile.
    /// @param u Profile to check.
    /// @throws std::invalid_argument if any position is negative.
    void validate(const std::vector<int> &u);

    /// @brief Generates k random profiles with n positions each, values in [1, N].
    /// @param n Number of positions.
    /// @param k Number of profiles.
    /// @param N Maximum position value.
    /// @param seed If given, re-seeds the shared engine first (for reproducible runs).
    /// @return The generated profiles.
    /// @throws std::invalid_argument if n, k or N is not positive.
    std::vector<std::vector<int>> random(const int &k, const int &n, const int &N, const std::optional<unsigned> &seed = std::nullopt);

    /// @brief Prints a profile to std::cout, e.g. [2, 3, 1].
    /// @param u Profile to print.
    void print(const std::vector<int> &u);
}