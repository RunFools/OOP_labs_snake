#pragma once

#include "MyList.h"

template<typename T>
class Node {
public:
    T value;
    Node* prev = nullptr;
    Node* next = nullptr;

    Node(const T& value) : value(value) {}
};

template<typename T>
class MyLinkedList : public MyList<T> {
private:
    Node<T>* head = nullptr;
    Node<T>* tail = nullptr;

public:
    MyLinkedList() = default;

    T&       front()       override;
    const T& front() const override;
    T&       back()        override;
    const T& back()  const override;
    int      size()  const override;

    void push(T, int) override;
    void push_front(T) override;
    void push_back(T) override;
    void pop(int)     override;
    void pop_back()   override;

    T&       operator[](int);
    const T& operator[](int) const;

    class Iterator {
        Node<T>* cur;
    public:
        Iterator(Node<T>* n = nullptr) : cur(n) {}

        T& operator*()  const { return cur->value; }
        T* operator->() const { return &cur->value; }

        Iterator& operator++() { cur = cur->next; return *this; }

        bool operator!=(const Iterator& o) const { return cur != o.cur; }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end()   { return Iterator(nullptr); }
};

#include "../MyLinkedList.cpp"