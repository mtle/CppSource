// ./cpp/string/easy-valid-palindrome-ii.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        string s{"acucucubucucucua"};
        //string s{"aba"};
        cout << "\n   S=" << s;
        Solution sol;
        cout << "\n1. "
             << sol.validPalindrome(s);

        cout << "\n2. "
             << sol.validPalindrome_opt(s);
        return 55;
    }
    bool validPalindrome_opt(const string& s)
    {
        if (1 == s.length()) 
            return true;
        int i=0, j=s.size() - 1;

        for (; i<j && s[i] == s[j]; ++i, --j);
        if (s[i+1] == s[j]) ++i;
        else if (s[i] == s[j-1]) --j;
        else
            return false;
        
        for (; i<j; ++i, --j)
        {
            if (s[i] != s[j])
                return false;
        }
        return true;
    }
    bool validPalindrome(string s)
    {
        if (s.empty())
            return true;

        // 1. Find unmatched characters from ends
        int left = 0, right = s.length() - 1;
        while (left < right && s[left] == s[right])
        {
            ++left;
            --right;
        }

        cout << "\nleft=" << left << ", right=" << right << endl;
        // 2. Check left and right of the unmatched char for palindrome
        return isPalindrome(s, left + 1, right) || isPalindrome(s, left, right - 1);
    }

private:
    bool isPalindrome(const string &s, int start, int end)
    {
        for (; start < end; ++start, --end)
        {
            if (s[start] != s[end])
                return false;
        }
        return true;
    }
};

/**
 * https://leetcode.com/problems/valid-palindrome-ii/
 */