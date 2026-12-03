// ./cpp/list/med-add-two-numbers-represented-by-linked-lists.hpp
#include "../Nodes.hpp"

class Solution
{
public:
    IListNode *addTwoLists(IListNode *&r1, IListNode *&r2)
    {
        // remove [0] prefix nodes
        const auto rmv = [](IListNode *&n) -> void {
            while (n) {
                IListNode *t = n;
                n = n->next;
                if (t->data == 0) {
                    t->next = nullptr;
                    delete t;
                }
            } 
        };
        rmv(r1);
        rmv(r2);
        if (!r1) return r2;
        else if (!r2) return r1;
        
        r1 = reverse(r1);
        r2 = reverse(r2);
        
        IListNode *r = nullptr;
        int carry = 0;

        const auto addNodes = [&carry](IListNode *n1, IListNode *n2) -> IListNode* {
            const int sum = carry + n1->data + n2->data;
            carry = sum / 10;
            return new IListNode(sum % 10);
        };

        auto *h1=r1, *h2=r2;
        for (; h1 && h2; h1 = h1->next, h2 = h2->next)
        {
            auto t = addNodes(h1, h2);
            t->next = r;
            r = t;
        }
        
        IListNode *zero = new IListNode(0);
        IListNode *n = h1 ? h1 : h2;
        for (;n; n=n->next)
        {
            auto t = addNodes(n, zero);
            t->next = r;
            r = t;
        }
        if (carry != 0)
        {
            auto t = new IListNode(carry);
            t->next = r;
            r = t;
        }
        delete zero;
        return r;
    }
private:
    IListNode *reverse(IListNode *h)
    {
        if (!h)
            return nullptr;

        IListNode *next = nullptr;
        while (h)
        {
            auto t = h->next;
            h->next = next;
            next = h;
            if (!t) break;
            h = t;
        }
        return h;
    }
};

int solve()
{
  IListNode *h1 = build_sll(vi{1,1,1});
  IListNode *h2 = build_sll(vi{8,9});
  
  print_sll(h1);
  print_sll(h2);
  cout << endl;

  Solution sol;
  auto h = sol.addTwoLists(h1, h2);
  
  DBG_PRINT("Result: ");
  print_sll(h);
  delete_sll(h);
  delete_sll(h1);
  delete_sll(h2);

  return 0;
}

/**
 * https://www.geeksforgeeks.org/problems/add-two-numbers-represented-by-linked-lists/1
 */