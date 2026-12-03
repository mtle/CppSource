// ./cpp/array/easy-sorted-merge-arrays.hpp

/*

Given two integer arrays, each of which is sorted in increasing order, merge them into 
a single array in increasing order, and return it.

Input: X = [1, 3, 5, 7], Y = [2, 4, 6]
Output: [1, 2, 3, 4, 5, 6, 7]

*/

#include "../typedefs.hpp"
#include "../utilities.hpp"
#include <algorithm>
#include <iterator>

using namespace std;

class Solution
{
public:
    int test()
    {
        vi v1 = {1, 3, 5, 7};
        vi v2 = {2, 4, 6};
        const vi r = merge(v1, v2);
        
        cout<<"\nResult: " << r << '\n';
        return 55;
    }
    vi merge(vi const &X, vi const &Y)
    {
        vi r;
        merge_re(r, X.cbegin(), X, Y.cbegin(), Y);
        return r;
        //return merge_it(X,Y);
    }
private:
    void merge_re(vi& r, vicit i1, vi const &X, vicit i2, vi const &Y)
    {
        if (i1 == X.cend())
        {
            std::copy(i2, Y.cend(), std::back_inserter(r));
            return;
        }
        if (i2 == Y.cend())
        {
            std::copy(i1, X.cend(), std::back_inserter(r));
            return;
        }
        if (*i1 < *i2)
        {
            r.emplace_back(*i1);
            merge_re(r, ++i1, X, i2, Y);
        }
        else if (*i1 > *i2)
        {
            r.emplace_back(*i2);
            merge_re(r, i1, X, ++i2, Y);
        }
        else
        {
            r.emplace_back(*i1);
            r.emplace_back(*i2);
            merge_re(r, ++i1, X, ++i2, Y);
        }
    }

    vi merge_it(vi const &X, vi const &Y)
    {
        vi r;
        
        for (int i=0, j=0; i<X.size() && j<Y.size();)
        {
            if (X[i] < Y[j])
            {
                r.push_back(X[i++]);
            }
            else if (X[i] > Y[j])
            {
                r.push_back(Y[j++]);
            }
            else
            {
                r.push_back(Y[j++]);
                r.push_back(X[i++]);
            }
            
            if (j == Y.size())
            {
                while(i < X.size()) r.push_back(X[i++]);
                break;
            }
            if (i == X.size())
            {
                while(j < Y.size()) r.push_back(Y[j++]);
                break;
            }
        }
        
        return r;
    }
};

/*** ALGO
 * compare and then add element to resultant vector
 */