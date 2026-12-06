// ./cpp/list/easy-union-of-two-linked-list.hpp
#include "../Nodes.hpp"

class Solution
{
public:
    IListNode *makeUnion(IListNode *head1, IListNode *head2)
    {
        // code here
        makeUnion(head1);
        makeUnion(head2);

        return head;
    }

private:
    unordered_set<int> list1;
    //unordered_set<int> dups;
    IListNode *head = nullptr;
    IListNode *back = nullptr;

    void makeUnion(IListNode *list)
    {
        for (auto p = list; p; )
        {
            auto t = p;
            p = p->next;
            t->next = nullptr;

            auto emp = list1.emplace(t->data);
            if (!emp.second)
            {
                //dups.emplace(t->data);
                delete t;
            }
            else
            {
                if (!head)
                {
                    head = t;
                    back = t;
                }
                else
                {
                    back->next = t;
                    back = t;
                }
            }
        }
    }
};

int solve()
{
    IListNode *h1 = build_sll(vi{9,6,4,2,3,8});
    IListNode *h2 = build_sll(vi{1,2,8,6,2});
    print_sll(h1);
    print_sll(h2);

    Solution sol;
    auto r = sol.makeUnion(h1, h2);
    
    print_sll(r);
    delete_sll(r);
    //delete_sll(h1);
    //delete_sll(h2);
    return 0;
}

/**
 * https://www.geeksforgeeks.org/problems/union-of-two-linked-list/
 */