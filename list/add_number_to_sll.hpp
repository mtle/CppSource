/** $add_number_to_sll.hpp
 *
 * Given a single-digit number k and a singly-linked list whose nodes stores digits
 * of a non-negative number, add k to the linked list.

 * Input: List = 9 —> 9 —> 9 —> 3 —> nullptr, k = 7
 * Output: 1 —> 0 —> 0 —> 0 —> 0 —> nullptr
 * Explanation: The input linked list represents the number 9993. Adding a 
 * single-digit number 7 results in linked list corresponding to the number 10000.
 */
#include "../Nodes.hpp"

class Solution
{
public:
  template <typename T>
	void addDigit(Node<T>* &head, const T& k)
	{
		// Write your code here...
	}
};

int solve()
{
  IListNode* h3 = new IListNode(7);
  IListNode* h2 = new IListNode(9, h3);
  IListNode* h1 = new IListNode(9, h3);
  IListNode* h  = new IListNode(9, h2);

  print_sll(h);
  Solution sol;
  sol.addDigit<int>(h, 7);

  delete_sll(h);
  return 0;
}
