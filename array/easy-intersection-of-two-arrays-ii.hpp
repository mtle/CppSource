// ./cpp/array/easy-intersection-of-two-arrays-ii.hpp

#include "../typedefs.hpp"
#include "../utilities.hpp"

class Solution
{
public:
    int test()
    {
        vi v1 = {1,2,2,4};
        vi v2 = {4,2, 2, 2, 2, 1, 1, 1, 3};

        cout << '\n' << intersect_bsearch(v1, v2);
        return 55;
    }

    vi intersect_bsearch(vi& v1, vi& v2)
    {
        /** ALGO
         * 1. sort the vectors
         * 2. find intersection
         */
        sort(v1.begin(), v1.end());
        sort(v2.begin(), v2.end());
        size_t i = 0, j = 0;
        vi r;
        while (i<v1.size() && j<v2.size())
        {
            while (v1[i] < v2[j]) ++i;
            while (v2[j] < v1[i]) ++j;
            if (v1[i] == v2[j])
            {
                int c1=1, c2=1;
                const int common = v1[i];
                while (v1[++i] == common) ++c1;
                while (v2[++j] == common) ++c2;
                r.insert(r.end(), min(c1,c2), common);
            }
        }
        return r;
    }

    vi intersect(vi& v1, vi& v2)
    {
        unordered_map<int,int> m1, m2;
        for (auto& e : v1)
        {
            if (m1.find(e) != m1.end()) ++m1[e];
            else m1[e] = 1;
        }
        for (auto& e : v2)
        {
            if (m2.find(e) != m2.end()) ++m2[e];
            else m2[e] = 1;
        }
        
        vi r;
        for (const auto& [k,v] : m2)
        {
            if (m1.find(k) != m1.cend())
            {
                const int n = min(m1[k], m2[k]);
                r.insert(r.begin(), n, k);
            }
        }
        return r;
    }
};

/**
 * 350. Intersection of Two Arrays II

Given two integer arrays nums1 and nums2, return an array of their intersection. Each element in the result 
must appear as many times as it shows in both arrays and you may return the result in any order.

Example 1:

Input: nums1 = [1,2,2,1], nums2 = [2,2]
Output: [2,2]

Example 2:

Input: nums1 = [4,9,5], nums2 = [9,4,9,8,4]
Output: [4,9]
Explanation: [9,4] is also accepted.

Constraints:

    1 <= nums1.length, nums2.length <= 1000
    0 <= nums1[i], nums2[i] <= 1000

Follow up:

    What if the given array is already sorted? How would you optimize your algorithm?
    What if nums1's size is small compared to nums2's size? Which algorithm is better?
    What if elements of nums2 are stored on disk, and the memory is limited such that you cannot load all elements into the memory at once?

 */