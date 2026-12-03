// ./cpp/string/easy-reverse-letters-then-special-characters-in-a-string.hpp

#include "../typedefs.hpp"
#include <functional>

class Solution
{
public:
    int test()
    {
        string s {")ebc#da@f("};
        cout << '\n' << reverseByType(s);
        
        return 55;
    }
    string reverseByType(string s)
    {
        reverseByType(s, [](unsigned char c) { return 0 == std::isalpha(c); }); // !alpha
        reverseByType(s, [](unsigned char c) { return 0 != std::isalpha(c); }); // alpha

        return s;
    }
private:
    void reverseByType(string&s, const std::function<bool(int)>& func)
    {
        char *fwd_ptr = &s[0];
        char *rev_ptr = &s[s.length() - 1];

        while (true)
        {
            while (fwd_ptr != rev_ptr && func(static_cast<unsigned char>(*fwd_ptr)))
                ++fwd_ptr;
            while (fwd_ptr != rev_ptr && func(static_cast<unsigned char>(*rev_ptr)))
                --rev_ptr;
            if (fwd_ptr >= rev_ptr)
                break;
            swap(*fwd_ptr, *rev_ptr);
            ++fwd_ptr;
            --rev_ptr;
        }
    }
};

/**
 * https://leetcode.com/problems/reverse-letters-then-special-characters-in-a-string/
 */