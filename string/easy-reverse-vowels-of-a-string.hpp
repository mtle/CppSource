// ./cpp/string/easy-reverse-vowels-of-a-string.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        string s{"IceCreAm"};
        cout << '\n' << reverseVowels(s);

        return 55;
    }
    string reverseVowels(string s)
    {
        for (int i=0, j=s.size() - 1; i<j;)
        {
            while (i<j && !isVowel(tolower(s[i]))) ++i;
            while (j>i && !isVowel(tolower(s[j]))) --j;
            if (i<j) 
            {
                swap(s[i++], s[j--]);
            }
        }
        
        return s;
    }
private:
    bool isVowel(char ch)
    {
        return vowels.find(ch) != vowels.end();
    }
    const unordered_set<char> vowels{'a', 'e', 'i', 'o', 'u'};
};

/**
* https://leetcode.com/problems/reverse-vowels-of-a-string/
*/