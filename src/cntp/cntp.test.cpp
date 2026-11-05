#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "cntp.hpp"

#include <stdexcept>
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

    // Example from main.cpp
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
