#ifndef SINGLY_LINKEDLIST_HPP
#define SINGLY_LINKEDLIST_HPP

#include <iostream>
#include <memory>

template <typename T>
struct Node
{
    Node(const T& v) : val(v), next(nullptr) {}

    T val;
    Node<T>* next;
};

template <typename T>
class SinglyLinkedList
{
public:
    SinglyLinkedList() : head(nullptr) {}
    SinglyLinkedList(Node<T>* n) : head(n) {}
    ~SinglyLinkedList()
    {
        //std::cout << "dtor was called...";
        while (head !=nullptr)
        {
            auto t = head;
            head = head->next;
            //std::cout << "\ndeleting " << t->val;
            delete t;
        }
    }
    void insertAt(Node<T>* prev, const T& v)
    {
        auto n = new Node(v);
        n->next = prev->next;
        prev->next = n;
    }
    void insert(const T& v)
    {
        auto n = new Node(v);
        n->next = head->next;
        head->next = n;
    }
    void print() const
    {
        auto p = head;
        std::cout << "\nlist: ";
        for (; p != nullptr; p = p->next)
        {
            std::cout << '[' << p->val << "] -> ";
        }
        std::cout << '\n';
    }
    void deleteNodes(const T& v)
    {
        if (!head) return;

        auto t = head;
        while (t->next != nullptr)
        {
            auto c = t->next;
            if (c->val == v)
            {
                t->next = c->next;
                delete c;
            }
            else
            {
                t = c;
            }
        }
        if (head->val == v)
        {
            auto c = head;
            head = head->next;
            delete c;
        }
    }
private:
  Node<T>* head;
};

#endif //SINGLY_LINKEDLIST_HPP
