// ./cpp/list/easy-minimum-pair-removal-to-sort-array-i.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    int minimumPairRemodata(vector<int>& v)
    {
        int last_idx = v.size() - 1;
        int n_operations = 0;
        int idx = 0;
        for (idx = findminPair(v, last_idx); idx != v.size(); idx = findminPair(v, last_idx))
        {
            removePair(v, idx);
            ++n_operations;
            --last_idx;
            if (isNondecreaesing(v, last_idx))
                break;
        }
        return n_operations;
    }
private:
    bool isNondecreaesing(const vi& v, int end)
    {
        for (int i=0; i<end; ++i)
            if (v[i] > v[i+1])
                return false;
        return true;
    }
    void removePair(vi& v, int idx)
    {
        // replace v[idx] with v[idx] + v[idx+1]
        v[idx] += v[idx + 1];

        // shift the rest of the elements left one position
        while (++idx < v.size() - 1 && v[idx] != MAX_VAL)
        {
            v[idx] = v[idx+1];
        }
        // set the last element to max
        v[idx] = MAX_VAL;
    }
    int findminPair(vi& v, int end)
    {
        if (v.size() <= 2)
            return v.size();

        // return the start index of the least sum pair
        INT64 min_sum = MAX_VAL;
        int idx = v.size();
        for (int i=0; i < end; ++i)
        {
            if (v[i] != v[i+1] && min_sum > v[i] + v[i+1])
            //if (min_sum > v[i] + v[i+1])
            {
                min_sum = v[i] + v[i+1];
                idx = i;
            }
        }

        return idx;
    }
    
    const int MAX_VAL = 1000000;
};

int solve()
{
    vector<int> v{5,2,3,1}; //(10, 1);
    Solution sol;
    cout << '\n' << sol.minimumPairRemodata(v);
    cout << '\n' << v;
    return 55;
}

/**
 * https://leetcode.com/problems/minimum-pair-removal-to-sort-array-i/
 */