// ./cpp/list/med-rearrange-linked-list-in-place.hpp
#include "../Nodes.hpp"

class Solution {
  public:
    IListNode *inPlace(IListNode *root) {
        // exclude the root node, split into 2 halves
        // reverse the 2nd half
        // merge the 2nd list into the 1st
        IListNode *p = root;
        IListNode *q = root;
        while(q->next && q)
        {
            p = p->next;
            q = q->next->next;
        }
        q = p->next;
        p->next = nullptr;
        q = reverse(nullptr, q);
        p = root;

#if DEBUG
        cout<< "\np-list: ";
        print_sll(p);
        cout<< "\nq-list: ";
        print_sll(q);
        cout << endl;
#endif
        
        while (q)
        {
            // p: [1] -> [2] -> [3] -> [4] -> [5] -> []
            // q: [9] -> [8] -> [7] -> [6] -> []
            // root: 1 9 2 8 3 7 4 6 5
            auto t = q;
            q = q->next;
            t->next = p->next;
            p->next = t;
            p = t->next;
        }

        return root;
    }

private:
    IListNode *reverse(IListNode *prev, IListNode *curr)
    {
        auto t = curr->next;
        curr->next = prev;

        if (t == nullptr)
            return curr;
        return reverse(curr, t);
    }
};

int solve()
{
    vector<int> v{1,2,3,4,5,6,7,8};
    IListNode *h = build_sll(v);

    Solution sol;
    h = sol.inPlace(h);

    print_sll(h);
    delete_sll(h);

    return 0;
}
/**
 * https://www.geeksforgeeks.org/problems/rearrange-linked-list-in-place/1
 */