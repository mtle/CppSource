// ./cpp/list/easy-intersection-of-two-sorted-linked-lists.hpp
#include "../Nodes.hpp"

class Solution {
  public:
    IListNode *findIntersection(IListNode* head1, IListNode* head2) {
        // code goes here.
        IListNode *ll = nullptr;
        IListNode *p1 = head1;
        IListNode *p2 = head2;
        while (p1 && p2)
        {
            if (p1->data < p2->data)
                p1 = p1->next;
            else if (p2->data < p1->data)
                p2 = p2->next;
            else
            {
                IListNode *t = new IListNode(p1->data);
                t->next = ll;
                ll = t;
                p1 = p1->next;
                p2 = p2->next;
            }
        }
        
        return ll;
    }
};

int solve()
{
    IListNode *h1 = build_sll(vi{1, 2, 3, 4, 6});
    IListNode *h2 = build_sll(vi{2,4,6,8});
    
    Solution sol;
    auto r = sol.findIntersection(h1, h2);
    
    print_sll(r);
    delete_sll(h1);
    delete_sll(h2);
    delete_sll(r);
    return 0;
}
/**
 * https://www.geeksforgeeks.org/problems/intersection-of-two-sorted-linked-lists/
 */