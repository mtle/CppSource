// ./cpp/array/quick-select.hpp

#include "../typedefs.hpp"
#include <random>

namespace {
int generate_rn(const pair<int,int>& range) {
    // 1. Obtain a random seed from the hardware
    std::random_device rd;

    // 2. Initialize the standard Mersenne Twister engine with the seed
    std::mt19937 gen(rd());

    // 3. Define the distribution range [inclusive, inclusive]
    std::uniform_int_distribution<int> distrib(range.first, range.second);

    // 4. Generate the random number
    const int random_num = distrib(gen);

    std::cout << "Random number between " << range.first << " and " << range.second << ": " << random_num << std::endl;
    return random_num;
}
};

class QuickSelectAlg
{
public:
    int kthLargest(vi& v, int kth)
    {
        return quickSelect(v, kth);
    }
private:
    int partition(vi &v, int start, int end, int k)
    {
        const int pi = v[start];
        while (true)
        {
            while (v[start] <= pi)
                ++start;
            while (v[end] >= pi)
                --end;
            if (start >= end)
                break;
            swap(v[start], v[end]);
        }
        return end;
    }

    int quickSelect(vi &v, int k)
    {
        if (k >= v.size())
            return -1;
        int start = 0, end = v.size() - 1;
        int idx = -1;
        cout << v << endl;
        while (true)
        {
            if (start == end)
                return v[start];
            idx = partition(v, start, end, k);
            cout << "idx; " << idx << '\t' << v << endl;
            if (idx - start == k - 1)
                return v[idx];
            else if (idx - start > k - 1)
                end = --idx;
            else
                start = ++idx;
            //idx = partition(v, start, end);
        }
        return v[idx];
    }
};

class Solution
{
public:
    int solve()
    {
        vi v{3, 2, 3, 1, 2, 4, 5, 5, 6};
        QuickSelectAlg qs;
        cout << '\n' << qs.kthLargest(v, 4);
        return 55;
    }
};
