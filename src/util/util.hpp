#pragma once

#include <utility>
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

    /// @brief Seeds the shared random engine, for reproducible runs.
    void seed(const unsigned &seed);

    /// @brief Checks whether an integer vector is a valid Copy-Number Profile.
    /// @throws std::invalid_argument if any position is negative.
    void validate(const std::vector<int> &u);

    /// @brief Prints a profile to std::cout, e.g. [2, 3, 1].
    void print(const std::vector<int> &u);

    /// @brief Simulates a CNT instance by evolving a random full binary tree from the diploid root (Section 5).
    /// @param k Number of leaves.
    /// @param m Maximum number of events per edge.
    /// @param rho Probability of an event being an amplification.
    /// @return The leaf profiles and the parameters that generated them.
    /// @throws std::invalid_argument if k, n or m is not positive, or rho is not a probability.
    Instance random_tree(const int &k, const int &n, const int &m, const double &rho);

    /// @brief Generates a random pair of zero-free profiles at exactly distance k. With no zeros, the distance is half
    /// the total jump size of v - u (padded with 0 at both ends), so v - u is built from blocks of alternating sign
    /// whose heights add up to k.
    /// @param N Maximum position value.
    /// @param k Distance between the profiles.
    /// @return The source and target profiles, values in [1, N].
    /// @throws std::invalid_argument if n or N is not positive, k is negative, or k > n(N - 1).
    std::pair<std::vector<int>, std::vector<int>> random_pair(const int &n, const int &N, const int &k);

    /// @brief Generates a profile with values drawn uniformly from [0, N].
    /// @throws std::invalid_argument if n is negative or N is not positive.
    std::vector<int> random_profile(const int &n, const int &N);
}