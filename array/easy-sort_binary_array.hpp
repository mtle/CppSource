// ./cpp/array/easy-sort_binary_array.hpp

/*
Given a binary array, in-place sort it in linear time and constant space. The output should contain all zeroes, followed by all ones.

Input : [1, 0, 1, 0, 1, 0, 0, 1]
Output: [0, 0, 0, 0, 1, 1, 1, 1]

Input : [1, 1]
Output: [1, 1]

*/
#include <vector>

class Solution
{
public:
    int test()
    {
        sortArray({1,0,1,0,1,0,0,1});
        return 55;
    }
    void sortArray(std::vector<int> &v)
    {
        // Write your code here...
        const size_t sz = v.size();
        for (size_t i=0, j=sz - 1; i < j;)
        {
            if (v[i] == 1 && v[j] == 0)
            {
                std::swap(v[i], v[j]);
                ++i;
                --j;
                continue;
            }
            if (v[i] == 0) ++i;
            if (v[j] == 1) --j;
        }
    }
};
