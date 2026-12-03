// ./cpp/string/score-validator.hpp

#include "../typedefs.hpp"

class Solution
{
public:
    int test()
    {
        cout << '\n' << scoreValidator({"WD","NB","0","4","4"});
        return 55;
    }
    vi scoreValidator(const vs& events)
    {
        long counter = 0;
        long score = 0;
        
        for (const auto& s : events)
        {
            if (s == "W")
            {
                ++counter;
            }
            else if (s == "WD" || s == "NB")
            {
                ++score;
            }
            else
            {
                score += stol(s);
            }
            if (counter == 10)
                break;
        }

        return vector<int>{score, counter};
    }
};
/**
 * https://leetcode.com/problems/score-validator/description/
 */