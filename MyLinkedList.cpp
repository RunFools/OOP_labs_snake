#include <stdexcept>
#include "MyLinkedList.h"

template<typename T>
T& MyLinkedList<T>::front() {
    return head->value;
}

template<typename T>
const T& MyLinkedList<T>::front() const {
    return head->value;
}

template<typename T>
T& MyLinkedList<T>::back() {
    return tail->value;
}

template<typename T>
const T& MyLinkedList<T>::back() const {
    return tail->value;
}

template<typename T>
int MyLinkedList<T>::size() const {
    if (!head) return 0;
    int i = 1;
    Node<T>* cur = head;
    while (cur->next) {
        ++i;
        cur = cur->next;
    }
    return i;
}

template<typename T>
void MyLinkedList<T>::push(T value, int index) {
    if (index < 0) throw std::out_of_range("Index out of range");

    if (index == 0) {
        push_front(value);
        return;
    }

    Node<T>* cur = head;
    for (int i = 0; cur && i < index; ++i)
        cur = cur->next;

    if (!cur) {
        push_back(value);
        return;
    }

    Node<T>* node = new Node<T>(value);
    node->prev = cur->prev;
    node->next = cur;
    cur->prev->next = node;
    cur->prev = node;
}

template<typename T>
void MyLinkedList<T>::push_front(T value) {
    Node<T>* node = new Node<T>(value);
    node->next = head;
    if (head) head->prev = node;
    else tail = node;
    head = node;
}

template<typename T>
void MyLinkedList<T>::push_back(T value) {
    Node<T>* node = new Node<T>(value);
    node->prev = tail;
    if (tail) tail->next = node;
    else head = node;
    tail = node;
}

template<typename T>
void MyLinkedList<T>::pop(int index) {
    if (index < 0) throw std::out_of_range("Index out of range");
    Node<T>* cur = head;
    for (int i = 0; cur && i < index; ++i)
        cur = cur->next;
    if (!cur) throw std::out_of_range("Index out of range");

    if (cur->prev) cur->prev->next = cur->next;
    else head = cur->next;
    if (cur->next) cur->next->prev = cur->prev;
    else tail = cur->prev;

    delete cur;
}

template<typename T>
void MyLinkedList<T>::pop_back() {
    if (!tail) return;
    Node<T>* tmp = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete tmp;
}

template<typename T>
T& MyLinkedList<T>::operator[](int index) {
    if (index < 0) throw std::out_of_range("Index out of range");
    Node<T>* cur = head;
    for (int i = 0; cur; ++i, cur = cur->next)
        if (i == index) return cur->value;
    throw std::out_of_range("Index out of range");
}

template<typename T>
const T& MyLinkedList<T>::operator[](int index) const {
    if (index < 0) throw std::out_of_range("Index out of range");
    Node<T>* cur = head;
    for (int i = 0; cur; ++i, cur = cur->next)
        if (i == index) return cur->value;
    throw std::out_of_range("Index out of range");
}
