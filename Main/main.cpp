#include <test_interface.hpp>
#include <test_object.hpp>
#include <iostream>

/*
#include "./utilities.hpp"
#include "./typedefs.hpp"
//#include "./list/test_singlylinkedlist.hpp"
//#include "./list/med-add-two-numbers-represented-by-linked-lists.hpp"
//#include "./array/quick-select.hpp"

namespace MAIN
{
using namespace std;

class Solution
{
   unordered_map<int, int> m;
   void insertFrequency(int key, int freq)
   {
      if (m.end() != m.find(key))
            m[key] += freq;
        else
            m[key] = freq;
   }
   void getFrequency(const vector<int> &v, int lo, int hi)
   { // Input: [2, 2, 2, 4, 4, 4, *5, 5, 6, 8, 8, 9, 9]
      cout << "getFreq: (" << lo << ", " << hi << ") - (" << v[lo] << ", " << v[hi] << ')' << endl;
      if (lo == hi || v[hi] == v[lo])
         return insertFrequency(v[lo], 1 + hi - lo);

      const int mid = (lo + hi) / 2;

      getFrequency(v, lo, mid);
      getFrequency(v, mid + 1, hi);
   }

   int binsearch(const vi& v, int k, int start, int end)
   {
      int mid = (start + end) / 2;
      while (start < end)
      {
         if (v[mid] == k)
            break; //return mid;
         else if (v[mid] > k)
            end = mid - 1;
         else
            start = mid + 1;
         mid = (start + end) / 2;
      }
      return mid;
   }

public:
   unordered_map<int, int> findFrequency(vector<int> const &v)
   {
      getFrequency(v, 0, v.size() - 1);
      return m;
   }

   string lowest_Number_by_Removing_k_digits(string& s, int k)
   {
      stack<char> st;
      const int sz = s.length() - 1 - k;
      
      if (k==0) return s;
      else if (k>=s.length()) return "0";

      for (char ch : s)
      {
         while (k>0 && !st.empty() && st.top()>ch) {
            st.pop();
            --k;
         }
         st.push(ch);
         if (st.size()==1 && st.top()=='0')
            st.pop();
      }
      while (st.size() > sz) st.pop();
      for (int i=sz-1; !st.empty(); --i) {
         s[i] = st.top();
         st.pop();
      }

      return s.substr(0, sz);
   }
};


int solve()
{
   //vi v{4, 3, 6, 2, 1, 5, 7,8,9,9};
   vi v{2, 2, 2, 4, 4, 4, 5, 5, 6, 8, 8, 9, 9};
   string s{"765028321"};

   Solution sol;
   auto res = sol.lowest_Number_by_Removing_k_digits(s, 5);

   return 0;
}
} // end ns MAIN
*/

int main(int argc, char **argv)
{
   //Solution sol;
   //auto r = sol.solve();
   //auto r = MAIN::solve();
   TestInterface ti;
   ti.print();
   TestObject to;
   to.print();
   // std::cout << "\nSUCCESS: " << r << std::endl;

   return 0;
}
