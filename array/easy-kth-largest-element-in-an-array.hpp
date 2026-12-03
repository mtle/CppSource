// ./cpp/array/easy-kth-largest-element-in-an-array.hpp

#include "../typedefs.hpp"

class Solution
{
    priority_queue<int, vi, greater<int>> pq;
public:
    int solve()
    {
        vi v{3, 2, 3, 1, 2, 4, 5, 5, 6};
        cout << '\n' << findKthLargest(v, 4);
        return 55;
    }

    int findKthLargest(vi& v, int k)
    {
        int start = 0;
        int end = v.size() - 1;
        int idx = partition(v, start, end);
        // left half

        cout << "\nafter partition: idx=" << idx << '\t' << v << endl;

        for (const auto e : v)
            push(e, k);
        return pq.top();
    }
private:
    int partition(vi& v, int start, int end)
    {
        int pivot = v[start];  // pick the 1st element as pivot
        int i = start, j = end;
        while (true) {
            while (pivot > v[i]) ++i;
            while (pivot <= v[j]) --j;
            if (i>j) break;
            swap(v[i], v[j]);
        }
        return i;
    }
    void push(int e, int k)
    {
        pq.push(e);
        if (pq.size() > k)
        {
            pq.pop();
        }
    }
};

/**
 * Given an integer array nums and an integer k, return the kth largest element in the array.
Note that it is the kth largest element in the sorted order, not the kth distinct element.

Can you solve it without sorting?



Example 1:

Input: nums = [3,2,1,5,6,4], k = 2
Output: 5

Example 2:

Input: nums = [3,2,3,1,2,4,5,5,6], k = 4
Output: 4



Constraints:

    1 <= k <= nums.length <= 105
    -104 <= nums[i] <= 104

 */