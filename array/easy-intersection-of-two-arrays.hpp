// ./cpp/array/easy-intersection-of-two-arrays.hpp

#include "../typedefs.hpp"
#include <unordered_set>

using namespace std;

class Solution
{
public:
    int test()
    {
        const vi v1 { 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 100, 100 };
        const vi v2 { 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 100, 100};

        const vi r = intersection(v1, v2);
        cout << '\n' << r << '\n';
        return 55;
    }
    vi intersection(const vi& v1, const vi& v2)
    {
        unordered_set<int> t1{v1.begin(), v1.end()};
        unordered_set<int> t2{v2.begin(), v2.end()};
        vector<int> r;
        for (const auto &e : t2)
        {
            const auto y = t1.emplace(e);
            if (!y.second)
                r.emplace_back(e);
        }
        return r;
    }
};


/**
 * Given two integer arrays nums1 and nums2, return an array of their intersection. Each element in the result
   must be unique and you may return the result in any order.


Example 1:

Input: nums1 = [1,2,2,1], nums2 = [2,2]
Output: [2]

Example 2:

Input: nums1 = [4,9,5], nums2 = [9,4,9,8,4]
Output: [9,4]
Explanation: [4,9] is also accepted.



Constraints:

    1 <= nums1.length, nums2.length <= 1000
    0 <= nums1[i], nums2[i] <= 1000

 */