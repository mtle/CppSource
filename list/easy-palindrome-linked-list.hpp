// ./cpp/list/easy-palindrome-linked-list.hpp
#include "../Nodes.hpp"

class Solution
{
public:
    bool isPalindrome(IListNode *head)
    {
        if (!head || !head->next)
            return true;

        // pointer to 2nd half
        auto h2 = head;
        for (auto h1=h2; h1; h2 = h2->next)
            for (int i=0; h1 && i<2; ++i, h1 = h1->next);

        // auto t = h2;
        h2 = reverse(nullptr, h2);

        cout << "\nhead: ";
        for (auto t = head; t; t = t->next)
            cout << t << "->";
        cout << "[]" << endl;
        cout << "\nh2: ";
        for (auto t = h2; t; t = t->next)
            cout << t << "->";
        cout << "[]" << endl;

        for (; h2 && head; h2 = h2->next, head = head->next)
        {
            if (h2->data != head->data)
                return false;
        }
        return true;
    }

private:
    IListNode *reverse(IListNode *p, IListNode *n)
    {
        auto t = n->next;
        n->next = p;
        if (!t)
            return n;

        return reverse(n, t);
    }
};

int solve()
{
    std::vector<int> v{1,2,3,2,1};
    IListNode *h = build_sll(v);
    print_sll(h);
    
    for (const IListNode *t = h; t; t = t->next)
        cout << t << "->";
    cout << "[]" << endl;
    for (const IListNode *t = h; t; t = t->next)
        cout << hex << '[' << reinterpret_cast<uintptr_t>(t) << "]->";
    cout << "[]" << endl;

    Solution sol;
    const char *r = sol.isPalindrome(h) ? "true" : "false";

    cout << r;
    return 0;
}

/**
 * https://leetcode.com/problems/palindrome-linked-list/
 */