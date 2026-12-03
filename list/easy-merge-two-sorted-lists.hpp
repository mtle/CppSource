// ./cpp/list/easy-merge-two-sorted-lists.hpp

#include "../Nodes.hpp"

/**
 * Definition for singly-linked list.
 * struct Node {
 *     int data;
 *     Node *next;
 *     Node() : data(0), next(nullptr) {}
 *     Node(int x) : data(x), next(nullptr) {}
 *     Node(int x, Node *next) : data(x), next(next) {}
 * };
 */
class Solution
{
public:
    IListNode* mergeTwoLists_recur(IListNode* l1, IListNode* l2)
    {
        return merge(l1, l2);
    }

    IListNode* mergeTwoLists(IListNode* list1, IListNode* list2)
    {
        if (!list1)
            return list2;
        else if (!list2)
            return list1;

        IListNode* head = new IListNode(0);
        IListNode* curr = head;
      
        while( list1 && list2 )
        {
            while (list1 && list1->data <= list2->data)
            {
                curr->next = list1;
                curr = list1;
                list1 = list1->next;
            }
            while (list2 && list2->data <= list1->data)
            {
                curr->next = list2;
                curr = list2;
                list2 = list2->next;
            }
        }
        curr = curr->next;
        if (list1) 
            curr = list1;
        if (list2)
            curr = list2;
            
        curr = head->next;
        head->next = nullptr;
        delete head;
        return curr;
    }

private:
    IListNode* merge(IListNode* l1, IListNode* l2)
    {
        if (!l1) return l2;
        else if (!l2) return l1;
        else if (!l1 && !l2) return nullptr;

        IListNode* n;
        
        if (l1->data <= l2->data)
        {
            n = l1;
            n->next = merge(n->next, l2);
        }
        else
        {
            n = l2;
            n->next = merge(l1, n->next);
        }
        return n;
    }
};

int solve()
{
    vector<int> v1{1,1,2,4};
    IListNode *l1 = build_sll(v1);
    print_sll(l1);
    
    vector<int> v2{1,3,3,4};
    IListNode *l2 = build_sll(v2);
    print_sll(l2);

    Solution sol;
    auto r = sol.mergeTwoLists(l1, l2);
    print_sll(r);
    delete_sll(r);
    return 55;
}
/**
 * https://leetcode.com/problems/merge-two-sorted-lists/?envType=problem-list-v2&envId=dowlhhid
 */