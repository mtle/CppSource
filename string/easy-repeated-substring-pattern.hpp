// ./cpp/string/easy-repeated-substring-pattern.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        std::cout << '\n' << repeatedSubstringPattern("abab");
        return 55;
    }
    bool repeatedSubstringPattern(string s)
    {
        return string{s+s}.find(s, 1) < s.length();
    }
};

/**
 * https://leetcode.com/problems/repeated-substring-pattern/
 */