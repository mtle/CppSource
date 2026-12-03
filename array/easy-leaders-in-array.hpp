// ./cpp/array/easy-leaders-in-array.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    vector<int> leaders(vector<int> &arr)
    {
        // code here
        stack<int> s;
        for (int e : arr)
        {
            while (!s.empty() && s.top() < e)
                s.pop();
            s.push(e);
        }

        vector<int> v(s.size());
        for (int i = v.size() - 1; !s.empty(); --i, s.pop())
            v[i] = s.top();
        return v;
    }
};

int solve()
{
    vi v{10, 4, 2, 4, 1};
    Solution sol;

    cout << '\n' << sol.leaders(v) << endl;
    return 55;
}
/**
 * https://www.geeksforgeeks.org/problems/leaders-in-an-array-1587115620/
 */