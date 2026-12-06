// ./cpp/list/easy-intersection-of-two-linked-lists.hpp
#include "../Nodes.hpp"

class Solution
{
public:
        
    IListNode *getIntersectionNode(IListNode *headA, IListNode *headB)
    {
        unordered_set<uintptr_t> nodes;
        for (IListNode *n=headA; n; n = n->next)
            nodes.emplace(reinterpret_cast<uintptr_t>(n));
      
        for (IListNode *n=headB; n; n=n->next)
        {
            auto f = nodes.find(reinterpret_cast<uintptr_t>(n));
            if (f != nodes.end())
                return n;
        }
        
        return nullptr;
    }

    IListNode *getIntersectionNode_opt(IListNode *headA, IListNode *headB)
    {
        // O(n+m) and O(1) memory solution
        // reverse A
        // append B to A
        // find the intersection node
        
        if (!headA || !headB)
            return nullptr;
        if (headA == headB)
            return headA;

        // reverse A
        IListNode* const head = reverseList(headA);
        print_sll(head);

        // append B to A
        headA = head;
        while (headA->next != nullptr) headA = headA->next;
        headA->next = headB;

        // cycle detection
        // find the intersection node
        headA = head;
        headB = head;
        while (headB)
        {
            headA = headA->next;
            headB = headB->next->next;
            if (headA == headB) break;
        }
        cout << '\n' << headA << '\n' << headB << '\n';

        headA = head;
        while (headA != headB)
        {
            headA = headA->next;
            headB = headB->next;
        }
        return headA;
    }

private:
    IListNode *reverseList(IListNode *head)
    {
        if (!head || !head->next)
            return head;

        IListNode *p = head;
        head = head->next;
        p->next = nullptr;
        while (head)
        {
            IListNode *t = head->next;
            head->next = p;
            p = head;
            head = t;
        }
        return p;
    }
};


int solve()
{
    // 5-2-1
    IListNode *inter = new IListNode(1);
    inter = new IListNode(2, inter);
    inter = new IListNode(5, inter);

    // 10-11-12-5
    IListNode *l1 = new IListNode(12, inter);
    l1 = new IListNode(11, l1);
    l1 = new IListNode(10, l1);
    print_sll(l1);
    // 20-21-22-23-5
    IListNode *l2 = new IListNode(23, inter);
    l2 = new IListNode(22, l2);
    l2 = new IListNode(21, l2);
    l2 = new IListNode(20, l2);
    print_sll(l2);

    Solution sol;
    auto n = sol.getIntersectionNode(l1, l2);
    std::cout << "\nInter = " << n << '\n';

    n = sol.getIntersectionNode_opt(l1, l2);
    std::cout << "\nInter = " << n << '\n';

    return 55;
}
/**
 * https://leetcode.com/problems/intersection-of-two-linked-lists/
 */