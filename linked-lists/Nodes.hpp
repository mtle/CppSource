#ifndef NODES_HPP
#define NODES_HPP

#include "typedefs.hpp"
#include <memory>

const int PRINT_SIZE = 10;


/**
 *** ListNode *************************************************************
 */
template <typename T>
struct ListNode
{
    ListNode() {}
    ListNode(const T& v) : data(v) {}
    ListNode(const T& v, ListNode* next): data(v), next(next) { /* insert new node at the head/front */ }
    ~ListNode() { 
        next = nullptr;
        DBG_PRINT('[', data, ']', " was deleted\n");
    }

    friend std::ostream& operator<<(std::ostream& os, const ListNode<T>* n)
    {
        os << '[' << n->data << ']';
        return os;
    }

    T data;
    ListNode<T> *next = nullptr;
};

using IListNode = ListNode<int>;

/**
 *** ListNodeXY *************************************************************
 */
template <typename X, typename Y>
class ListNodeXY
{
public:
    ListNodeXY() {}
    ListNodeXY(const X& x, const Y& y): x(x), y(y) {}
    ListNodeXY(const X& x, const Y& y, ListNodeXY *next): x(x), y(y), next(next) {}
    ListNodeXY(const std::pair<X,Y>& xy): x(xy.first), y(xy.second) {}
    ListNodeXY(const std::pair<X,Y>& xy, ListNodeXY *next): x(xy.first), y(xy.second), next(next) {}
    ~ListNodeXY()
    {
        next = nullptr;
        DBG_PRINT('[', x, ',', y, ']', " was deleted\n");
    }

    friend std::ostream& operator<<(std::ostream& os, const ListNodeXY<X,Y>* n)
    {
        os << '[' << n->x << ',' << n->y << ']';
        return os;
    }

    X x;	// x-coordinate
    Y y;	// y-coordinate
    ListNodeXY<X,Y> *next = nullptr;
};


/**
 *** TreeNode *************************************************************
 */
template <typename T>
struct TreeNode
{
    TreeNode() {}
    TreeNode(const T& d) : data(d) {}
    ~TreeNode() {
        left = right = nullptr; 
        DBG_PRINT('[', data, ']', " was deleted\n");
    }

    friend std::ostream& operator<<(std::ostream& os, const TreeNode<T>* n)
    {
        os << '[' << n->data << ']';
        return os;
    }

    T data;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};


/**
 *** Common node functions ************************************************
 */
template <typename X, typename Y>
ListNodeXY<X,Y>* build_sll(const std::vector<std::pair<X,Y>>& v)
{
    ListNodeXY<X,Y> *n = nullptr;

    for (auto it=v.crbegin(); it != v.crend(); ++it)
        n = new ListNodeXY<X,Y>(*it, n);

    return n;
}

template <typename T>
ListNode<T>* build_sll(const std::vector<T>& v)
{
    ListNode<T> *n = nullptr;

    for (auto it=v.crbegin(); it != v.crend(); ++it)
        n = new ListNode<T>(*it, n);

    return n;
}

template <typename T>
void delete_sll(T n)
{
    //DBG_PRINT("delete_sll: ", reinterpret_cast<uintptr_t>(n), '\n');
    if (n == nullptr) return;
    delete_sll(n->next);
    //auto t = n->next;
    DBG_PRINT("deleting ", n, '\n');
    delete n;
}

template <typename T>
void print_sll(const T *head)
{
    size_t i = 1;
    for (auto t=head; t; t=t->next, ++i)
    {
        if (0 == (i % PRINT_SIZE))
            DBG_PRINT('\n');
        DBG_PRINT(t, " -> ");
    }
    DBG_PRINT("[]", '\n');
}

template <typename T>
void print_sll_ptr(const T *head)
{
    size_t i = 1;
    DBG_PRINT(std::hex);
    for (auto t=head; t; t=t->next, ++i)
    {
        if (0 == (i % PRINT_SIZE))
            DBG_PRINT('\n');
        uintptr_t pval = reinterpret_cast<uintptr_t>(t);
        DBG_PRINT('[', pval, "] -> ");
    }
    DBG_PRINT("[]", '\n');
}

/**
 *** SLL ********************************************************************
 */
template <typename T>
class SinglyLinkedList
{
public:
    SinglyLinkedList() {}
    SinglyLinkedList(ListNode<T> *n) : head(n) {}
    ~SinglyLinkedList()
    {
        // std::cout << "dtor was called...";
        while (head != nullptr)
        {
            auto t = head;
            head = head->next;
            // std::cout << "\ndeleting " << t->data;
            delete t;
        }
    }
    void insertAt(ListNode<T> *prev, const T &v)
    {
        auto n = new ListNode(v);
        n->next = prev->next;
        prev->next = n;
    }
    void insert(const T &v)
    {
        head = new ListNode(v, head);
        // auto n = new ListNode(v);
        // n->next = head->next;
        // head->next = n;
    }
    void print() const
    {
        auto p = head;
        std::cout << "\nlist: ";
        for (; p != nullptr; p = p->next)
        {
            std::cout << '[' << p->data << "] -> ";
        }
        std::cout << '\n';
    }
    void deleteListNodes(const T &v)
    {
        if (!head)
            return;

        auto t = head;
        while (t->next != nullptr)
        {
            auto c = t->next;
            if (c->data == v)
            {
                t->next = c->next;
                delete c;
            }
            else
            {
                t = c;
            }
        }
        if (head->data == v)
        {
            auto c = head;
            head = head->next;
            delete c;
        }
    }

private:
    ListNode<T> *head = nullptr;
};

/**
 *** Tree *******************************************************************
 */
template <typename T>
//TreeNode<T>* build_tree(const std::vector<T>& v)
TreeNode<T>* build_tree(TreeNode<T>* n, const vector<T>& keys)
{
    TreeNode<T>* t = nullptr;
    
    return t;
}

template <typename T>
void delete_tree(TreeNode<T>* root)
{
    if (!root)
        return;
    delete_tree(root->left);
    delete_tree(root->right);
    delete root;
}

template <typename T>
bool isLeaf(const TreeNode<T>* n)
{
    return !n->left && !n->right;
}

template <typename T=int>
TreeNode<T>* build_tree_from_strings(const vs& vkeys)
{
    std::queue<std::string> keys{vkeys.begin(), vkeys.end()};
    const auto createNode = [&]() -> TreeNode<T>* {
        if (!keys.empty())
        {
            const string data = keys.front();
            keys.pop();
            if (data.compare("N") != 0 && data.compare("n") != 0)
                return new TreeNode<T>(stoi(data));
        }
        return nullptr;
    };

    DBG_PRINT('\n', "--- build_tree_from_strings: -------------", '\n');

    TreeNode<T>* root = nullptr;
    std::queue<TreeNode<T>*> q;

    while (!keys.empty())
    {
        if (!root) {
           root = createNode();
           q.push(root); 
        }
        if (q.empty())
            break;
        TreeNode<T>* n = q.front();
        q.pop();
        if (!n) continue;
        n->left = createNode();
        n->right = createNode();
        q.push(n->left);
        q.push(n->right);

        //DBG_PRINT(' ', n);
    }
    DBG_PRINT('\n', "-----------------------------", '\n');
    return root;
}

template <typename T>
class BinaryTree
{
    TreeNode<T>* root = nullptr;
public:
    BinaryTree() {}
    BinaryTree(TreeNode<T>* r) : root(r) {}
    BinaryTree(const T& data) {
        root = new TreeNode<T>(data);
    }
    virtual ~BinaryTree()
    {
        DBG_PRINT('\n', "~BinaryTree() was called. Deleting tree...", '\n');
        delete_tree(root);
    }

    virtual void build_tree(const vector<T>& keys)
    {
        DBG_PRINT('\n', "--- build_tree: -------------", '\n');
        for (const T& key : keys) {
            auto n = insert(key);
            DBG_PRINT(' ', n);
        }
        DBG_PRINT('\n', "-----------------------------", '\n');
    }

    TreeNode<T>* insert(const T& key)
    {
        auto n = new TreeNode<T>(key);
        if (!root) {
            root = n;
            return n;
        }
        return insert(root, n);
    }
    
    void printPreOrderTraversal() const
    {
        std::cout << "\n**Pre-Order Traversal:\n";
        preOrderTraversal(root);
        std::cout << "\n-------------------\n";
    }
    void printPostOrderTraversal() const
    {
        std::cout << "\n**Post-Order Traversal:\n";
        postOrderTraversal(root);
        std::cout << "\n-------------------\n";
    }
    void printInOrderTraversal() const
    {
        std::cout << "\n**In-Order Traversal:\n";
        inOrderTraversal(root);
        std::cout << "\n-------------------\n";
    }

    TreeNode<T>* invertTree()
    {
        return invertTree(root);
    }
protected:
    virtual TreeNode<T>* insert(TreeNode<T>* root, TreeNode<T>* n)
    {
        return nullptr;
    }
    TreeNode<T>* invertTree(TreeNode<T>* root)
    {
        if (!root) return root;

        auto left = invertTree(root->left);
        auto right = invertTree(root->right);
        root->right = left;
        root->left = right;
        return root;
    }
private:
    void preOrderTraversal(TreeNode<T>* node) const
    {
        if (!node)
            return;
        std::cout << node << ' ';
        inOrderTraversal(node->left);
        inOrderTraversal(node->right);
    }
    void postOrderTraversal(TreeNode<T>* node) const
    {
        if (!node)
            return;
        inOrderTraversal(node->left);
        inOrderTraversal(node->right);
        std::cout << node << ' ';
    }
    void inOrderTraversal(TreeNode<T>* node) const
    {
        if (!node)
            return;
        inOrderTraversal(node->left);
        std::cout << node << ' ';
        inOrderTraversal(node->right);
    }

private:
};

template <typename T>
class BST : public BinaryTree<T>
{
public:
    BST() {}
    BST(TreeNode<T>* r) : BinaryTree<T>(r) {}
    BST(const T& data) : BinaryTree<T>(data) {}
    ~BST() {}

protected:
    TreeNode<T>* insert(TreeNode<T>* root, TreeNode<T>* n) override
    {
        if (root->data >= n->data)
        {
            if (!root->left)
            {
                root->left = n;
                return n;
            }
            return insert(root->left, n);
        }
        else
        {
            if (!root->right)
            {
                root->right = n;
                return n;
            }
            return insert(root->right, n);
        }
    }
    };

#endif //NODES_HPP