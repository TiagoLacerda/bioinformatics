#include <iostream>
#include <algorithm>
#include <limits>
#include <vector>
#include <stdexcept>

/// @brief DP for computing the minimum cost of a sequence yielding q from p.
/// @param p
/// @param q
/// @return
int lemma3(const std::vector<int> &p, const std::vector<int> &q)
{
    if (p.size() != q.size())
    {
        throw std::invalid_argument("Cannot compare profiles with different lengths!");
    }

    if (p.size() > static_cast<size_t>(std::numeric_limits<int>::max()))
    {
        throw std::invalid_argument("Profile length too large for type 'int'!");
    }

    const int n = static_cast<int>(p.size());
    const int N = std::max(*std::max_element(p.begin(), p.end()), *std::max_element(q.begin(), q.end()));
    const int infinity = std::numeric_limits<int>::max() / 4;

    if (N >= infinity)
    {
        throw std::invalid_argument("N cannot be larger than or equal to infinity!");
    }

    std::vector<std::vector<int>> previous(N + 1, std::vector<int>(N + 1, infinity));

    for (int i = 0; i < n; ++i)
    {
        std::vector<std::vector<int>> current(N + 1, std::vector<int>(N + 1, infinity));

        for (int d = 0; d < N + 1; ++d)
        {
            for (int a = 0; a < N + 1; ++a)
            {

                if (q[i] > 0 && (d >= p[i] || q[i] != p[i] - d + a))
                {
                    continue;
                }
                else if (q[i] == 0 && d < p[i])
                {
                    continue;
                }
                else if (i == 0)
                {
                    current[d][a] = d + a;
                }
                else
                {
                    for (int d_ = 0; d_ < N + 1; ++d_)
                    {
                        for (int a_ = 0; a_ < N + 1; ++a_)
                        {
                            current[d][a] = std::min(current[d][a], previous[d_][a_] + std::max(d - d_, 0) + std::max(a - a_, 0));
                        }
                    }
                }
            }
        }

        previous = std::move(current);
    }

    int answer = infinity;

    for (const auto &row : previous)
    {
        for (const int cost : row)
        {
            answer = std::min(answer, cost);
        }
    }

    if (answer == infinity)
    {
        return -1;
    }

    return answer;
}

int main()
{
    int n;

    std::cout << "n: " << std::endl
              << " ";

    if (!(std::cin >> n))
        return 0;

    std::vector<int> p(n), q(n);

    std::cout << "p: " << std::endl
              << " ";

    for (int &x : p)
    {
        std::cin >> x;
        std::cout << " ";
    }

    std::cout << "q: " << std::endl
              << " ";

    for (int &x : q)
    {
        std::cin >> x;
        std::cout << " ";
    }

    int answer = lemma3(p, q);

    std::cout << "Answer: " << answer << '\n';

    return 0;
}
