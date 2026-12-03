// ./cpp/array/easy-relative-ranks.hpp
#include "../typedefs.hpp"

class Solution
{
    struct U
    {
        int score = 0;
        int idx = 0;
        U() {}
        U(int s, int i) : score(s), idx(i) {}
        bool operator<(const U& o) const { return score < o.score; }
    };
public:
    vector<string> findRelativeRanks_heap(vector<int> &score)
    {
        priority_queue<U> max_heap;
        for (int i=0; i<score.size(); ++i)
            max_heap.push(U(score[i], i));
        
        int rank = 0;
        vector<string> r(score.size());
        for (; !max_heap.empty(); max_heap.pop())
        {
            ++rank;
            const U& t = max_heap.top();
            if (1 == rank)
                r[t.idx] = "Gold Medal";
            else if (2 == rank)
                r[t.idx] = "Silver Medal";
            else if (3 == rank)
                r[t.idx] = "Bronze Medal";
            else
                r[t.idx] = to_string(rank);
        }
        return r;
    }

    vector<string> findRelativeRanks(vector<int> &score)
    {
        vector<int> v(score.begin(), score.end());
        cout << '\n'
             << v << endl;
        std::sort(v.begin(), v.end(), std::greater<int>());
        cout << v << endl;

        vector<string> r;
        for (const auto &k : score)
        {
            int i = 1 + bin_search(v, k, 0, v.size() - 1);
            if (1 == i)
                r.emplace_back("Gold Medal");
            else if (2 == i)
                r.emplace_back("Silver Medal");
            else if (3 == i)
                r.emplace_back("Bronze Medal");
            else
                r.emplace_back(to_string(i));
        }
        return r;
    }

private:
    int bin_search(const vector<int> &v, int k, int start, int end)
    {
        int mid = (start + end) / 2;
        if (k == v[mid])
            return mid;
        else if (k > v[mid])
            return bin_search(v, k, start, mid - 1);
        else
            return bin_search(v, k, mid + 1, end);
    }
};

int solve()
{
    vector<int> v{56, 42, 28, 63, 21, 14, 7, 49, 70, 0, 35};
    Solution sol;
    cout << '\n'
         << sol.findRelativeRanks_heap(v);

    return 0;
}

/**
 * https://leetcode.com/problems/relative-ranks/
 */
