// ./cpp/string/easy-find-the-index-of-the-first-occurrence-in-a-string.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        const string haystack{"leetcodesadbutsad"}, needle{"sad"};
        cout << strStr(haystack, needle);

        return 55;
    }
    int strStr(string haystack, string needle)
    {
        size_t i = 0;
        while (i < haystack.size() - needle.size())
        {
            size_t j = 0;
            for (;i<haystack.size() && haystack[i] != needle[j]; ++i);
            if (i > haystack.size() - needle.size())
                break;

            while(j < needle.size() && haystack[++i] == needle[++j]);
            
            if (j == needle.size())
                return i - j;
            ++i;
        }
        return -1;
    }
};

/**
 * https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/
 */