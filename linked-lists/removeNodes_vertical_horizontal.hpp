// removeNodes_vertical_horizontal.hpp
#include "../Nodes.hpp"

/*
Given a singly-linked list that stores a path formed by cells of a matrix,
remove the redundant nodes in that path. The path can be both vertical and
horizontal, but never diagonal. To determine the complete path, you need
the endpoints of all vertical and horizontal paths; middle nodes don't provide
any value and are therefore redundant. So, the resultant list should contain
coordinates of only endpoints of all vertical and horizontal paths.

Input : (0, 1) → (0, 5) → (0, 8)
                            ↓
                          (2, 8)
                            ↓
                          (5, 8)
                            ↓
                          (7, 8) → (7, 10) → (7, 12) → nullptr

Output: (0, 1) → (0, 8)
                   ↓
                 (7, 8) → (7, 12) → nullptr

*/


// ---------------------------------------------------------------
class Solution
{
  public:
    template <typename X, typename Y>
    void removeNodes(NodeXY<X,Y>* &head)
    {
      // Write your code here...
      NodeXY<X,Y>* h = head;
      NodeXY<X,Y>* n = h->next;
      while (n->next != nullptr)
      {
        if (h->x == n->x && h->x == n->next->x) // middle node - delete
        {
          auto t = n;
          h->next = n->next;
          DBG_PRINT("deleting [", t->x, ',', t->y, ']');
          delete t;
        }
        else if (h->y== n->y && h->y == n->next->y) // middle node - delete
        {
          auto t = n;
          h->next = n->next;
          DBG_PRINT("deleting [", t->x, ',', t->y, ']');
          delete t;
        }
        else // edge node
        {
          h = n;
        }
        n = h->next;
        //dbg_print(head);
      }
      DBG_PRINT("\nremoveNodes: ok");
      dbg_print(head);
    }
};

int solve()
{
  const std::vector<int,int> v{{0,1},{0,5},{0,8},{2,8},{5,8},{7,8},{7,10},{7,12}};
  NodeXY<int,int>* h1 = build_sll(v);
  //    NodeXY<X,Y>* h = new NodeXY(0,1, new NodeXY(0,5, new NodeXY(0,8)));

  print_sll(h1);
  Solution sol;
  sol.removeNodes<int,int>(h1);

  delete_sll(h1);
  return 0;
}
