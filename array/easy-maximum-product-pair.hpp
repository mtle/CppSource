// ./cpp/array/maximun-product-pair.hpp
/*

Given an integer array, find a pair with the maximum product in it.

Each input can have multiple solutions. The output should match with either one of them.

Input : [-10, -3, 5, 6, -2]
Output: (-10, -3) or (-3, -10) or (5, 6) or (6, 5)

Input : [-4, 3, 2, 7, -5]
Output: (3, 7) or (7, 3)

If no pair exists, the solution should return the pair (-1, -1).

Input : [1]
Output: (-1, -1)

*/

#include <climits>
#include <algorithm>
#include "../utilities.hpp"

class Solution
{
public:
    int test()
    {
        std::pair<int,int> r = findPair({-10, -3, 5, 6, -2});
        std::cout<<"\nResult: " << r.first << ", " << r.second << std::endl;
        
        r = findPair_eff({-10, -3, 5, 6, -2});
        std::cout<<"\nResult: " << r.first << ", " << r.second << std::endl;
        return 55;
    }

    std::pair<int,int> findPair_eff(const std::vector<int> &v)
    {
        if (v.size() < 2)
            return std::pair<int,int>(-1,-1);
            
        // Efficient: O(N)
        // Algo: find max (+), 2nd max(+), min(-), and 2nd min(-)
        // Return max(max1 * max2, min1 * min2)
        int max1 = 0, max2 = 0;
        int min1 = 0, min2 = 0;
        for (int idx=0; idx < v.size(); ++idx)
        {
            if (max2 < v[idx])
            {
                max2 = v[idx];
            }
            if (max1 < max2)
            {
                std::swap(max1, max2);
            }
            
            if (min2 > v[idx])
            {
                min2 = v[idx];
            }
            if (min1 > min2)
            {
                std::swap(min1, min2);
            }
        }
        // std::cout << max1 << ", " << max2 << ", " << min1 <<", " << min2 << '\n';
        if (max1 * max2 > min1 * min2)
            return std::pair<int,int>(max1,max2);
        else
            return std::pair<int,int>(min1,min2);
    }

    std::pair<int, int> findPair(std::vector<int> const &v)
    {
        std::pair<int,int> p(-1,-1);
        if (v.size() >= 2)
        {
            long max_prod = LONG_MIN;
            for (int i = 0; i < v.size() - 1; ++i)
            {
                for (int j = i + 1; j < v.size(); ++j)
                {
                    long t = v[i] * v[j];
                    if (t > max_prod)
                    {
                        p.first = v[i];
                        p.second = v[j];
                        max_prod = t;
                    }
                }
            }
        }
        return p;
    }
};

/**
 * max_prod = MIN;
 * pair<int, int> pair;
 * for i = [0, sz - 2, 1]:
 *  prod = v[i]
 *  for j = [i+1, sz-1, 1]:
 *     t = v[i] * v[j]
 *     if max_prod < t:
 *          prod = t;
 *          pair = (i, j) 
 */