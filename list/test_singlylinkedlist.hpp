// ./cpp/list/test_singlylinkedlist.hpp

#ifndef TEST_SINGLYLINKEDLIST_HPP
#define TEST_SINGLYLINKEDLIST_HPP

#include "../Nodes.hpp"

template <typename T>
class Solution
{
public:
  bool isPalindrome(Node<T> *head)
  {
    //  code here
    if (!head || !head->next)
      return head;

    auto h2 = head;
    auto tail = head;
    auto p = head;
    while (p && p->next)
    {
      tail = h2;
      h2 = h2->next;
      p = p->next->next;
    }

    h2 = reverse(tail, h2);
    p = head;
    while (h2 != tail)
    {
      if (p->data != h2->data)
        return false;
      p = p->next;
      h2 = h2->next;
    }

    return true;
  }

private:
  Node<T> *reverse(Node<T> *prev, Node<T> *curr)
  {
    Node<T> *t = curr->next;
    while (t)
    {
      curr->next = prev;
      prev = curr;
      curr = t;
      t = t->next;
    }
    curr->next = prev;
    return curr;

    /*Node *t = curr->next;
    curr->next = prev;
    if (!t)
        return curr;
    return reverse(curr, t);*/
  }
};


int solve()
{
  Node<int> *h1 = build_sll(vi{1,2,1,0,1,2,1});
  //Node<char> *h2 = build_sll(vector<char>{'a','a','b'});
  
  print_sll(h1);
  //print_sll_ptr(h1);
  //print_sll(h2);
  cout << endl;

  Solution<int> sol;
  cout << sol.isPalindrome(h1) << endl;
  
  DBG_PRINT("Result: ");
  print_sll(h1);
  delete_sll(h1);
  //delete_sll(h2);

  return 0;
}
#endif //TEST_SINGLYLINKEDLIST_HPP
