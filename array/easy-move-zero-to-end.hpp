// ./cpp/array/easy-move-zero-to-end.hpp
/*

Given an integer array, in-place move all zeros present in it to the end. The solution should maintain the relative order of items in the array and should not use constant space.

Input : [6, 0, 8, 2, 3, 0, 4, 0, 1]
Output: [6, 8, 2, 3, 4, 1, 0, 0, 0]

*/

#include "../utilities.hpp"

class Solution
{
public:
    int test()
    {
        std::vector<int> v = {6, 0, 8, 2, 3, 0, 4, 0, 1};
        rearrange(v);
        std::cout << v;
        return 55;
    }
    void rearrange(std::vector<int> &v)
    {
        int i = 0, j = 0;

        while (j < v.size())
        {
            while (v[i] != 0) ++i;

            j = i;
            while (++j < v.size()) // && v[j] != 0)
            {
                if (v[j] == 0)
                    continue;

                std::swap(v[i++], v[j]);
                break;
            }
        }
    
    }
};

/** ALGO:
 * Use 2 pointers i and j
 * Loop:
 *  when e = 0: set i = e
 *  continue, then
 *      if e != 0:
 *          swap(v[i], v[j])
 *          i = j
 */