// ./cpp/array/easy-longest-common-prefix-string.hpp

/**
Write a function to find the longest common prefix string amongst an array of strings.

If there is no common prefix,
return an empty string "".

Example 1 :
Input : strs = [ "flower", "flow", "flight" ]
Output : "fl"

Example 2 :
Input : strs = [ "dog", "racecar", "car" ]
Output : "" Explanation : There is no common prefix among the input strings.

Constraints :

1 <= strs.length <= 200 
0 <= strs[i].length <= 200 
strs[i] consists of only lowercase English letters if it is non - empty.
*/

#include "../typedefs.hpp"
#include "../utilities.hpp"
#include <algorithm>

using namespace std;

class Solution
{
public:
    int test()
    {
        const vvs vs{
            {"flower", "flow", "flight"},
            {"dog", "racecar", "car"}};

        for (const auto& s : vs)
        {
            const string r = longestCommonPrefix(s);
            cout << r << '\n';
        }
        return 55;
    }
    string longestCommonPrefix(const vector<string>& s)
    {
        pair<int, string> longest_prefix(0,"");

        vscit i1 = s.cbegin();
        vscit i2 = next(i1);
        while(++i2 != s.cend())
        {
            const auto r = countPrefix2(*i1, *i2);
            //const auto r = countPrefix(i1, i2);

            if (r.first > longest_prefix.first)
            {
                longest_prefix.first = r.first;
                longest_prefix.second = r.second;
            }
            ++i1;
        }
        
        return longest_prefix.second;
    }
private:
    pair<int,string> countPrefix2(const string& s1, const string& s2)
    {
        pair<int,string> r(0, "");
        
        if (s1.length() > 0 && s2.length() > 0)
        {
            int i=0;
            while(i < s1.length() && i < s2.length())
            {
                if (s1[i] == s2[i])
                {
                    ++r.first;
                    r.second.push_back(s1[i]);
                }
                ++i;
            }
        }

        return r;
    }
    pair<int,string> countPrefix(vscit i1, vscit i2)
    {
        pair<int,string> r(0, "");
        const string& s1 = *i1;
        const string& s2 = *i2;
        
        if (s1.length() > 0 && s2.length() > 0)
        {
            int i=0;
            while(i < s1.length() && i < s2.length())
            {
                if (s1[i] == s2[i])
                {
                    ++r.first;
                    r.second.push_back(s1[i]);
                }
                ++i;
            }
        }

        return r;
    }
};
