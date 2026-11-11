#pragma once

#include "../util/util.hpp"

#include <vector>

namespace cnt
{
    /// @brief Generates the 324 CNT instances of Section 5, 3 for each combination of k, n, m and rho.
    /// Seed the shared engine with util::seed first for a reproducible dataset.
    /// @return The simulated instances.
    std::vector<util::Instance> dataset();
}
