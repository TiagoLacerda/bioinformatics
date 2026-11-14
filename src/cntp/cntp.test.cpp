#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "cntp.hpp"
#include "../util/util.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

TEST_CASE("lemma3: identical profiles cost nothing")
{
    CHECK(cntp::lemma3({2, 2, 2}, {2, 2, 2}) == 0);
    CHECK(cntp::lemma3({1, 4, 0, 3}, {1, 4, 0, 3}) == 0);
}

TEST_CASE("lemma3: single events")
{
    // One amplification / deletion over the whole profile.
    CHECK(cntp::lemma3({2, 2, 2}, {3, 3, 3}) == 1);
    CHECK(cntp::lemma3({2, 2, 2}, {1, 1, 1}) == 1);

    // One event over a segment.
    CHECK(cntp::lemma3({2, 2, 2, 2}, {2, 4, 4, 2}) == 2);
}

TEST_CASE("lemma3: multiple events")
{
    // (2,2,+1), (3,3,-1)
    CHECK(cntp::lemma3({2, 2, 2}, {2, 3, 1}) == 2);

    CHECK(cntp::lemma3({7, 4, 8, 3, 8}, {3, 2, 2, 5, 4}) == 14);
}

TEST_CASE("lemma3: deleting positions")
{
    // (1,3,-2) loses every position at once.
    CHECK(cntp::lemma3({2, 2, 2}, {0, 0, 0}) == 2);

    // Lose position 2 first, then (1,3,+1) skips it.
    CHECK(cntp::lemma3({2, 1, 2}, {3, 0, 3}) == 2);
}

TEST_CASE("lemma3: positions that are 0 in both profiles are ignored")
{
    CHECK(cntp::lemma3({2, 0, 2}, {3, 0, 3}) == 1);
    CHECK(cntp::lemma3({0, 2, 2, 0}, {0, 1, 1, 0}) == 1);
}

TEST_CASE("lemma3: nothing left after ignoring 0 positions")
{
    CHECK(cntp::lemma3({0, 0}, {0, 0}) == 0);
    CHECK(cntp::lemma3({}, {}) == 0);
}

TEST_CASE("lemma3: unreachable target")
{
    // A lost position can't be recovered.
    CHECK(cntp::lemma3({0}, {1}) == -1);
    CHECK(cntp::lemma3({2, 0, 2}, {2, 1, 2}) == -1);
}

TEST_CASE("lemma3: invalid input")
{
    CHECK_THROWS_AS(cntp::lemma3({2, 2}, {2, 2, 2}), std::invalid_argument);
    CHECK_THROWS_AS(cntp::lemma3({2, -1, 2}, {2, 2, 2}), std::invalid_argument);
    CHECK_THROWS_AS(cntp::lemma3({2, 2, 2}, {2, -1, 2}), std::invalid_argument);
}

namespace
{
    using Algorithm = int (*)(const std::vector<int> &, const std::vector<int> &);

    const std::vector<std::pair<const char *, Algorithm>> shamir = {
        {"alg1", cntp::alg1},
        {"alg2", cntp::alg2},
    };
}

TEST_CASE("alg1/alg2: identical profiles cost nothing")
{
    for (const auto &[name, algorithm] : shamir)
    {
        CAPTURE(name);
        CHECK(algorithm({2, 2, 2}, {2, 2, 2}) == 0);
        CHECK(algorithm({1, 4, 0, 3}, {1, 4, 0, 3}) == 0);
    }
}

TEST_CASE("alg1/alg2: single events")
{
    for (const auto &[name, algorithm] : shamir)
    {
        CAPTURE(name);
        CHECK(algorithm({2, 2, 2}, {3, 3, 3}) == 1);
        CHECK(algorithm({2, 2, 2}, {1, 1, 1}) == 1);
        CHECK(algorithm({2, 2, 2, 2}, {2, 4, 4, 2}) == 2);
    }
}

TEST_CASE("alg1/alg2: multiple events")
{
    for (const auto &[name, algorithm] : shamir)
    {
        CAPTURE(name);
        CHECK(algorithm({2, 2, 2}, {2, 3, 1}) == 2);
        CHECK(algorithm({7, 4, 8, 3, 8}, {3, 2, 2, 5, 4}) == 14);
    }
}

TEST_CASE("alg1/alg2: deleting positions")
{
    for (const auto &[name, algorithm] : shamir)
    {
        CAPTURE(name);
        CHECK(algorithm({2, 2, 2}, {0, 0, 0}) == 2);
        CHECK(algorithm({2, 1, 2}, {3, 0, 3}) == 2);

        // Zero targets inside the profile (Q) and at its ends (padding).
        CHECK(algorithm({2, 3, 2}, {2, 0, 2}) == 3);
        CHECK(algorithm({3, 2, 2}, {0, 2, 2}) == 3);
        CHECK(algorithm({2, 2, 3}, {2, 2, 0}) == 3);
        CHECK(algorithm({2, 2, 2}, {0, 2, 0}) == 4);
    }
}

TEST_CASE("alg1/alg2: positions that are 0 in u are ignored")
{
    for (const auto &[name, algorithm] : shamir)
    {
        CAPTURE(name);
        CHECK(algorithm({2, 0, 2}, {3, 0, 3}) == 1);
        CHECK(algorithm({0, 2, 2, 0}, {0, 1, 1, 0}) == 1);
        CHECK(algorithm({0, 0}, {0, 0}) == 0);
        CHECK(algorithm({}, {}) == 0);
    }
}

TEST_CASE("alg1/alg2: unreachable target")
{
    for (const auto &[name, algorithm] : shamir)
    {
        CAPTURE(name);
        CHECK(algorithm({0}, {1}) == -1);
        CHECK(algorithm({2, 0, 2}, {2, 1, 2}) == -1);
    }
}

TEST_CASE("alg1/alg2: invalid input")
{
    for (const auto &[name, algorithm] : shamir)
    {
        CAPTURE(name);
        CHECK_THROWS_AS(algorithm({2, 2}, {2, 2, 2}), std::invalid_argument);
        CHECK_THROWS_AS(algorithm({2, -1, 2}, {2, 2, 2}), std::invalid_argument);
        CHECK_THROWS_AS(algorithm({2, 2, 2}, {2, -1, 2}), std::invalid_argument);
    }
}

TEST_CASE("alg1/alg2: match lemma3 and the known distance of random pairs")
{
    util::seed(0);

    for (int N = 2; N <= 5; ++N)
    {
        for (int k = 0; k <= std::min(8, 6 * (N - 1)); ++k)
        {
            auto [u, v] = util::random_pair(6, N, k);

            CAPTURE(N);
            CAPTURE(k);
            CHECK(cntp::lemma3(u, v) == k);

            for (const auto &[name, algorithm] : shamir)
            {
                CAPTURE(name);
                CHECK(algorithm(u, v) == k);
            }
        }
    }
}
