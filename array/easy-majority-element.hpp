// ./cpp/array/easy-majority-element.hpp
/*

Given an integer array of size `n`, return the element which appears more than `n/2` times. Assume that the input always contain the majority element.

Input : [2, 8, 7, 2, 2, 5, 2, 3, 1, 2, 2]
Output: 2

Input : [1, 3, 1, 1]
Output: 1

*/
#include "../utilities.hpp"

class Solution
{
private:
    size_t partition(std::vector<int> &v)
    {
        const int p = v[0];
        size_t i=0, j=v.size() - 1;
        //std::cout << "\npartition: p=" << p << ", v={" << v << "}\n";
        
        while(true)
        {
            while (v[i++] < p);
            while (v[j] > p) --j;
            if (i >= j) return i;
            std::swap(v[i], v[j]);
        }
        //std::cout << "\npartition: p=" << p << ", v={" << v << "}\n";
    }
    
public:
    int test()
    {
        std::vector<int> v{ 2, 8, 7, 2, 2, 5, 2, 3, 1, 2, 2 };
        findMajorityElement(v);
        std::cout << v;
        return 55;
    }
    int findMajorityElement(std::vector<int> &v)
    {
        // partition the vector

        // return the middle element
        return v[partition(v)];
    }
};
