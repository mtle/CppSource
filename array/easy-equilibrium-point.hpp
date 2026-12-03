// ./cpp/array/easy-equilibrium-point.hpp
#include "../typedefs.hpp"

class Solution
{
public:
   int findEquilibrium(const vector<int> &arr)
   {
    /** ALG:
     * compute total sum of the array
     * compute left_sum in the loop
     * right_sum = total - left_sum - arr[i]
     * if right_sum == left_sum; return i
     * return -1; otherwise
     */
      // code here
      long total = 0;
      long left_sum = 0;
      for (int e : arr)
         total += e;

      for (int i = 0; i < arr.size(); ++i)
      {
         int right_sum = total - left_sum - arr[i];
         if (left_sum == right_sum) 
            return i;
         left_sum += arr[i];
      }

      return -1;
   }
};

int solve()
{
    Solution sol;
   cout << sol.findEquilibrium({-7, 1, 5, 2, -4, 3, 0});

    return 0;
}

/**
 * https://www.geeksforgeeks.org/problems/equilibrium-point-1587115620/
 */