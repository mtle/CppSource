// ./cpp/array/easy-array-partition-max-of-min-pair-sums.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    int arrayPairSum(vi& v)
    {
        int max_sum = INT_MIN;
        int min_pair_sum = 0;
        
        cout << endl;
        for (int i=0, j=1; j<v.size(); ++j)
        {
            min_pair_sum = min(v[i], v[j]);
            cout << "\n(" << v[i] << ',' << v[j] << "), ";
            for (int p=j+1; p<v.size(); ++p)
            {
                for (int q=p+1; q<v.size(); ++q)
                {
                    min_pair_sum += min(v[p], v[q]);
                    cout << '(' << v[p] << ',' << v[q] << "), ";
                }
            }
            max_sum = max(max_sum, min_pair_sum);
        }

        return max_sum;
    }
};

int solve()
{
    vi v{6, 2, 6, 5, 1, 2};
    Solution sol;
    cout << '\n' << sol.arrayPairSum(v);
    return 55;
}
/**
 * https://leetcode.com/problems/array-partition/
 */