// ./cpp/array/easy-rearrange-array-4.hpp
/*

Given an array of positive and negative integers, in-place segregate them in linear time and constant space.
The output should contain all negative numbers, followed by all positive numbers.

Input : [9, -3, 5, -2, -8, -6, 1, 3]
Output: [-3, -2, -8, -6, 9, 5, 1, 3] or [-3, -2, -8, -6, 9, 5, 1, 3] or any other valid combination.

Input : [-4, -2, -7, -9]
Output: [-4, -2, -7, -9] or any other valid combination.

Input : [2, 4, 3, 1, 5]
Output: [2, 4, 3, 1, 5] or any other valid combination.

*/

#include "../utilities.hpp"

class Solution
{
public:
    int test()
    {
        std::vector<std::vector<int>> vv = {{9, -3, 5, -2, -8, -6, 1, 3},
                              {-4, -2, -7, -9},
                              {2, 4, 3, 1, 5}};
        for (auto& v : vv)
        {
            std::cout<< "\nv: " << v;
            rearrange(v);

            std::cout << "\nResult: " << v << std::endl;
        }
        return 55;
    }
    void rearrange(std::vector<int> &v)
    {
        for (int i = 0, j = v.size() - 1; i < j; ++i, --j)
        {
            while (i < v.size() && v[i] < 0) ++i;
            while (j >= 0 && v[j] > 0) --j;
            if (j > i)
                std::swap(v[i], v[j]);
        }
    }
};

/** ALGO
 * 2 pointer: front and back
 * if front is pos and back is neg, swap them
 */