#pragma once

#include <optional>
#include <vector>

namespace util
{
    /// @brief A simulated CNT instance and the parameters that generated it.
    struct Instance
    {
        int k, n, m;
        double rho;
        std::vector<std::vector<int>> leaves;
    };

    /// @brief Checks whether an integer vector is a valid Copy-Number Profile.
    /// @param u Profile to check.
    /// @throws std::invalid_argument if any position is negative.
    void validate(const std::vector<int> &u);

    /// @brief Generates k random profiles with n positions each, values in [1, N].
    /// @param k Number of profiles.
    /// @param n Number of positions.
    /// @param N Maximum position value.
    /// @param seed If given, re-seeds the shared engine first (for reproducible runs).
    /// @return The generated profiles.
    /// @throws std::invalid_argument if k, n or N is not positive.
    std::vector<std::vector<int>> random(const int &k, const int &n, const int &N, const std::optional<unsigned> &seed = std::nullopt);

    /// @brief Prints a profile to std::cout, e.g. [2, 3, 1].
    /// @param u Profile to print.
    void print(const std::vector<int> &u);

    /// @brief Simulates a CNT instance by evolving a random full binary tree from the diploid root (Section 5).
    /// @param k Number of leaves.
    /// @param n Number of positions.
    /// @param m Maximum number of events per edge.
    /// @param rho Probability of an event being an amplification.
    /// @param seed If given, re-seeds the shared engine first (for reproducible runs).
    /// @return The leaf profiles and the parameters that generated them.
    /// @throws std::invalid_argument if k, n or m is not positive, or rho is not a probability.
    Instance simulate(const int &k, const int &n, const int &m, const double &rho, const std::optional<unsigned> &seed = std::nullopt);

    /// @brief Generates the 324 CNT instances of Section 5, 3 for each combination of k, n, m and rho.
    /// @param seed If given, re-seeds the shared engine first (for reproducible runs).
    /// @return The simulated instances.
    std::vector<Instance> dataset(const std::optional<unsigned> &seed = std::nullopt);
}