// ./cpp/string/easy-convert-a-number-to-hexadecimal.hpp
#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        cout << '\n' << toHex(-2);
        return 55;
    }
    string toHex(int num)
    {
        if (num == 0)
            return "0";

        const string hex_chars{"0123456789abcdef"};
        unsigned n = num;
        string result;
        for (; n > 0; n = n / 16)
        {
            result = hex_chars[n%16] + result;
        }
        return result;
    }
};

/**
 * https://leetcode.com/problems/convert-a-number-to-hexadecimal/
 */