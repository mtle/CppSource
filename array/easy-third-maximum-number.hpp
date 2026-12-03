// ./cpp/array/third-maximum-number.hpp"

#include "../typedefs.hpp"
#include "../utilities.hpp"
#include <queue>
#include <limits>

class Solution
{
public:
    int test()
    {
        cout << '\n'
             << thirdMax({1, 2, 2, 5, 3, 5,3, 2, 1});
        return 55;
    }
    int thirdMax_pq(const vi& nums)
    {
        /** ALGO
         * Use hashset to remove duplicates in the array
         * push hashset elements onto PQ
         * return pq.top
         */

        unordered_set<int> s{nums.begin(), nums.end()};
        
        for (auto it=s.cbegin(); it != s.cend(); ++it)
            push(*it);
        
        /*while (!pq.empty())
        {
            cout << '\n' << pq.top();
            pq.pop();
        }*/

        return pq.top();
    }

    int thirdMax_hashset(const vi& nums)
    {
        /** ALGO
         * Use hashset to remove duplicates in the array
         * if size(s) <=2 return max
         * else find 3 and return the 3rd
         */

        unordered_set<int> s{nums.begin(), nums.end()};
        
        auto it = s.cbegin();

        if (s.size() == 1)
            return *it;
        else if (s.size() == 2)
        {
            const auto iit = next(it);
            return max(*it, *iit);
        }

        int max1, max2, max3;
        max1 = max2 = max3 = INT_MIN;
        for (; it != s.end(); ++it)
        {
            if (*it > max3)
                max3 = *it;
            if (max3 > max2)
                swap(max2, max3);
            if (max2 > max1)
                swap(max1, max2);
        }
        return max3;
    }
    int thirdMax(const vi& nums)
    {

        long long max1, max2, max3;

        max1 = nums[0];
        max2 = max3 = numeric_limits<long long>::min();

        for (size_t i = 1; i < nums.size(); ++i)
        {
            if (nums[i] == max1)
                continue;
            else if (nums[i] > max1)
            {
                max3 = max2;
                max2 = max1;
                max1 = nums[i];
            }
            else if (nums[i] == max2)
                continue;
            else if (nums[i] > max2)
            {
                max3 = max2;
                max2 = nums[i];
            }
            else if (nums[i] >= max3)
            {
                max3 = nums[i];
            }
        }
        if (max3 > numeric_limits<long long>::min())
            return int(max3);
        return int(max1);
    }

private:
    void push(int e)
    {
        pq.push(e);
        if (pq.size() > 3)
        {
            cout << "\nPoping " << pq.top();
            pq.pop();
        }
    }
private:
    priority_queue<int, vi, greater<int>> pq;
};

/**
 * Given an integer array nums, return the third distinct maximum number in this array.
 * If the third maximum does not exist, return the maximum number.



Example 1:

Input: nums = [3,2,1]
Output: 1
Explanation:
The first distinct maximum is 3.
The second distinct maximum is 2.
The third distinct maximum is 1.

Example 2:

Input: nums = [1,2]
Output: 2
Explanation:
The first distinct maximum is 2.
The second distinct maximum is 1.
The third distinct maximum does not exist, so the maximum (2) is returned instead.

Example 3:

Input: nums = [2,2,3,1]
Output: 1
Explanation:
The first distinct maximum is 3.
The second distinct maximum is 2 (both 2's are counted together since they have the same value).
The third distinct maximum is 1.



Constraints:

    1 <= nums.length <= 104
    -231 <= nums[i] <= 231 - 1


Follow up: Can you find an O(n) solution?
 */