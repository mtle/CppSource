// ./cpp/array/easy-find-all-numbers-disappeared-in-an-array.hpp

#include "../typedefs.hpp"
#include <bitset>

class Solution
{
public:
    int test()
    {
        vi v {4, 3, 2, 7, 8, 2, 3, 1};
        //vi v{2, 3, 4, 5, 6, 7, 8, 1};

        cout << findDisappearedNumbers_inplace(v);
        return 55;
    }
    vi findDisappearedNumbers_inplace(vi& v)
    {
        /** ALGO
         * Since the array [1..n] contains value 1..n, loop through it and arrange the elements
         * according to their values.
         * e.g. v[i] = 8 will go to the 7th cell - N.B. cpp starts from 0
         */
        vi r;
        //arrange(v);
        //arrange(v);
        rearrange(v);
        for (int i=0; i<v.size(); ++i)
        {
            int m = i+1;
            if (v[i] != m)
            {
                //cout << "\nm=" << m << ", v[" << i << "]=" << v[i];
                r.push_back(m);
            }
        }
        return r;
    }
    vi findDisappearedNumbers(const vi& v)
    {
        bitset<105> b(0);
        for (const auto& e : v)
            b.set(e);

        vi r;
        for (int i=1; i<v.size(); ++i)
        {
            if (!b[i]) r.emplace_back(i);
        }
        return r;
    }
    
private:
    void rearrange(vi& t)
    {
        int i=0;
        while (i<t.size())
        {
            const int correct = t[i] - 1;
            if (t[correct] != t[i])
                swap(t[i], t[correct]);
            else
                ++i;
        }
    }
    void arrange(vi& t)
    {
        for (int i=0; i<t.size(); ++i)
        {
            const int idx = t[i] - 1;
            if (idx != i)
                swap(t[i], t[idx]);
        }
    }
};

/**
 * Given an array nums of n integers where nums[i] is in the range [1, n], return an array of all 
 * the integers in the range [1, n] that do not appear in nums.


Example 1:

Input: nums = [4,3,2,7,8,2,3,1]
Output: [5,6]

Example 2:

Input: nums = [1,1]
Output: [2]

Constraints:

    n == nums.length
    1 <= n <= 105
    1 <= nums[i] <= n

Follow up: Could you do it without extra space and in O(n) runtime? You may assume the returned list does not count as extra space.
 */