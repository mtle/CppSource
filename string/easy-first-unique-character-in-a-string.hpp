//./cpp/string/easy-first-unique-character-in-a-string.hpp

#include "../typedefs.hpp"
#include <limits>

class Solution
{
public:
    int test()
    {
        string s{"leetcode"};
        const int idx = firstUniqChar_map(s);
        cout << '\n' << idx << "; " << s[idx];

        return 55;
    }
    
    int firstUniqChar_map(string s)
    {
        unordered_map<char,int> m;

        for (size_t i=0; i<s.size(); ++i)
        {
            if (m.find(s[i]) == m.end())
            {
                m[s[i]] = i;
            }
            else
            {
                m[s[i]] = INT_MAX;
            }
        }

        int idx = INT_MAX;
        for (const auto& [k,v] : m)
        {
            if (v < INT_MAX)
                idx = min(idx, v);
        }
        return idx;
    }

    int firstUniqChar(string s)
    {
        vector<int> v(26,-n);
        for (int i=0; i<s.size(); ++i)
        {
            const int j = s[i] - 'a';
            if (v[j] < 0)
                v[j] = i;
            else
                v[j] += n + i;
        }
        int idx = n;
        for (int e : v)
        {
            if (e >= 0)
                idx = min(idx, e);
        }
        return idx;
    }
    
private:
    const int n = 100000;
};

/**
 * https://leetcode.com/problems/first-unique-character-in-a-string/description/
 *
 Input: s = "leetcode"
 Output: 0
 */
