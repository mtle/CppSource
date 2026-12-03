// ./cpp/array/easy-next-greater-element-i.hpp"

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        vi v1{1,3,5,2,4};
        vi v2{6, 5, 4, 3, 2, 1, 7};

        cout << '\n' << nextGreaterElement_opt(v1, v2);
        return 55;
    }
    vector<int> nextGreaterElement(vector<int> &nums1, vector<int> &nums2)
    {
        vector<int> r;
        for (auto &e : nums1)
        {
            int next_max = -1;
            int i = 0;
            while (i<nums2.size() && e != nums2[i++]);
            while (i<nums2.size() && e >= nums2[i]) ++i;
            if (i < nums2.size())
                next_max = nums2[i];
            r.push_back(next_max);
        }
        return r;
    }
    vector<int> nextGreaterElement_opt(vector<int>& v1, vector<int>& v2)
    {
        stack<int> s;
        unordered_map<int,int> m;
        for (const auto &e : v2)
        {
            while (!s.empty() && e > s.top())
            {
                m[s.top()] = e;
                s.pop();
            }
            s.push(e);
        }

        vi r;
        for (const auto& e : v1)
        {
            if (const auto f = m.find(e); f != m.end())
                r.push_back(f->second);
            else
                r.push_back(-1);
        }
        return r;
    }
}; 
    /*
    https://leetcode.com/problems/next-greater-element-i/
    */