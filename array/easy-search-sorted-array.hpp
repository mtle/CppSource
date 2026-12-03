// ./cpp/array/easy-search-sorted-array.hpp
/*

Given a sorted integer array and a target, determine if the target exists in the array in logarithmic time.
If target exists in the array, the procedure should return the index of it.

Input: nums[] = [2, 3, 5, 7, 9], target = 7
Output: 3
Explanation: Element found at 4th (index 3) position

• If there are duplicate elements in the array, the procedure may return any index whose element is equal to the target.

Input: nums[] = [1, 2, 3, 4, 4, 5, 6, 7], target = 4
Output: 3 (or 4)
Explanation: Element found at the 4th (index 3) or 5th (index 4) position.

• If the target is not located, the procedure should return -1.

Input: nums[] = [1, 4, 5, 8, 9], target = 2
Output: -1

*/

#include "../typedefs.hpp"

class Solution
{
public:
    int test(){
        vi v = { 1,4,5,8,9 };
        int target = 3;
        std::cout << "\nResult: " << findIndex(v, target);
        return 55;
    } 
    
    int findIndex(const vi& v, int target)
    {
        return search(v, 0, v.size() - 1, target);
    }
    
private:
    int search(const vi& v, int start, int end, int target)
    {
        if (start >= end)
            return -1;

        int mid = (start + end) >> 1;
        
        if (v[mid] == target)
            return mid;
        else if (v[mid] > target)
            return search(v, start, mid - 1, target);
        else
            return search(v, mid + 1, end, target);
    }
};
