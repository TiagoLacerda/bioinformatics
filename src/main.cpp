#include "cntp/cntp.hpp"
#include "util/util.hpp"

#include <iostream>
#include <vector>

// TODO: Verify this answer.
// [7, 4, 8, 3, 8]
// [3, 2, 2, 5, 4]
// Answer: 14

int main()
{
    int k = 2, n = 5, N = 9;

    auto strands = util::random(k, n, N);

    auto u = strands[0];
    auto v = strands[1];

    util::print(u);
    util::print(v);

    int answer = cntp::lemma3(u, v);

    std::cout << "Answer: " << answer << '\n';

    return 0;
}
