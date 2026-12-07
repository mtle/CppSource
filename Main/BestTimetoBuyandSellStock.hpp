/***
    Say you have an array for which the ith element is the 
    price of a given stock on day i.

    If you were only permitted to buy one share of the stock and 
    sell one share of the stock, design an algorithm to find the 
    best times to buy and sell.
    The question is equivalent to the following:
      Find i and j that maximizes Aj – Ai, where i < j.
*/
#include <iostream>
#include <algorithm>
#include <vector>
typedef unsigned int uint;
using namespace std;

namespace Solution
{
  /**************************************************************************/
  int buySell(const vector<int>& v)
  {
    int max_profit=0;
    int profit;
    int buy=v[0];

    // v = 12, 7, 8, 15, 16, 11, 9, 10
    for (size_t x=1; x<v.size(); ++x) {
      profit = v[x] - buy;
      buy = std::min(buy, v[x]);
      max_profit = std::max(profit, max_profit);
    }
    return max_profit;
  }

  int test()
  {
    vector<int>v{12,7,8,15,16,11,9,10};
    cout<<"max profit = " << buySell(v) << endl;

  }
}
