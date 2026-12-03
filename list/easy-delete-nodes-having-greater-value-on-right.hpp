// ./cpp/list/easy-delete-nodes-having-greater-value-on-right.hpp

#include "../Nodes.hpp"

class Solution
{
public:
    IListNode *compute(IListNode *head)
    {
        if (!head->next)
            return head;
        auto t = compute(head->next);
        if (t->data > head->data)
        {
            delete head;
        }
        else
        {
            head->next = t;
            t = head;
        }
        return t;
    }
};

int solve()
{
    //vector<int> v{12, 15, 10, 11, 5, 6, 2, 3};
    vector<int> v{5,4,3,3,2,1}; //, 15, 10, 11, 5, 6, 2, 3};
    auto list = build_sll(v);
    print_sll(list);

    Solution sol;
    list = sol.compute(list);
    
    print_sll(list);
    delete_sll(list);
    
    return 0;
}

/**
 * https://www.geeksforgeeks.org/problems/delete-nodes-having-greater-value-on-right/1
 */