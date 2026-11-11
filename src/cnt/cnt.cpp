#include "cnt.hpp"

std::vector<util::Instance> cnt::dataset()
{
    std::vector<util::Instance> instances;

    for (const int k : {4, 6, 8})
    {
        for (const int n : {5, 10, 15, 20, 30, 40})
        {
            for (const int m : {1, 2, 3})
            {
                for (const double rho : {0.2, 0.4})
                {
                    for (int i = 0; i < 3; ++i)
                    {
                        instances.push_back(util::random_tree(k, n, m, rho));
                    }
                }
            }
        }
    }

    return instances;
}
