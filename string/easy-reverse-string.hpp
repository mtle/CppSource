// ./cpp/string/easy-reverse-string.hpp"

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        string s{"abcd"};
        int k = 2;
        cout << '\n' << reverseStr(s, k);

        //vector<char> v{'h', 'e', 'l', 'l', 'o'};
        //reverseString(v);

        //cout << v;
        return 55;
    }
    void reverseString(vector<char>& s)
    {
        for (int i=0, j=s.size() - 1; i<j; ++i, --j)
        {
            swap(s[i], s[j]);
        }
    }
    string reverseStr(string s, int k)
    {
        int start=0;
        char* pstart = nullptr;
        char* pend = nullptr;

        do {
            pstart = &s[start];
            
            const int sz = strlen(pstart);
            if (sz < k)
            {
                pend = pstart + sz - 1;
            }
            else
            {
                pend = pstart + k - 1;
            }
            reverseStr(pstart, pend);
            start += 2*k;
        } while(start < s.length());
        return s;
    }

private:
    /*void reverseStr(string& s, int k, int start, int end)
    {
        if (end < s.length())
            reverseStr(s, start, end);

        start += 2*k;
        const int remain = s.length() - start;
        if (remain > 2*k)
            reverseStr(s, k, start, start + k);
        else if (remain < 2*k && remain > k)
            reverseStr(s, start,  start + k);
    }*/
    void reverseStr(char* start, char* end)
    {
        while (start < end)
        {
            swap(*start, *end);
            ++start;
            --end;
        }
    }
};

/**
 * https://leetcode.com/problems/reverse-string/description/
 * https://leetcode.com/problems/reverse-string-ii/
 */