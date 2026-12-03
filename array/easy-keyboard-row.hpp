// ./cpp/array/easy-keyboard-row.hpp"

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        /*
        vi kb(26, 0);
        for (int i=0; i<kb2.size(); ++i)
        {
            const string& s = kb2[i];
            for (auto ch : s)
            {
                kb[tolower(ch) - 'a'] = i;
            }
        }
        cout << '\n' << kb;
        */

        //cout << '\n' << findWords2({"Hello"});
        vs words{"Hello", "Alaska", "Dad", "Peace"};
        cout << '\n' << findWords2(words);
        return 55;
    }
    vs findWords2(vs& words)
    {
        vs r;
        for (auto& s : words)
        {
            transform(s.begin(), s.end(), s.begin(), [](unsigned char ch){ return tolower(ch);});
            bool yes = true;
            const int rn = kb2[s[0] - 'a'];
            for (int i=1; i<s.length(); ++i)
            {
                if (kb2[s[i] - 'a'] != rn)
                {
                    yes = false;
                    break;
                }
            }
            if (yes)
                r.emplace_back(s);
        }
        return r;
    }
    vector<string> findWords(const vector<string> &words)
    {
        vs r;
        for (const string& s : words)
        {
            for (const auto& row : kb)
            {
                if (isPossible(row, s))
                    r.emplace_back(s);
            }
        }
        return r;
    }
private:
    bool isPossible(const unordered_set<char>& row, const string& s)
    {
        for (auto ch : s)
        {
            if (row.end() == row.find(tolower(ch)))
                return false;
        }
        return true;
    }
    const vector<unordered_set<char>> kb {
        {'q','w','e','r','t','y','u','i','o','p'},
        {'a','s','d','f','g','h','j','k','l'},
        {'z','x','c','v','b','n','m'}
    };
    const vi kb2{1,2,2,1,0,1,1,1,0,1,1,1,2,2,0,0,0,0,1,0,0,2,0,2,0,2};
};

/**
 * https://leetcode.com/problems/keyboard-row/description/
 */