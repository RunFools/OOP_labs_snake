#include <stdexcept>
#include "MyArrayList.h"

template<typename T>
MyArrayList<T>::MyArrayList(int count) {
    if (count < 0) throw std::out_of_range("negative size");
    if (count == 0) return;
    data = new T[count]();
    curSize = count;
    maxSize = count;
}

template<typename T>
T& MyArrayList<T>::front() {
    return data[0];
}

template<typename T>
const T& MyArrayList<T>::front() const {
    return data[0];
}

template<typename T>
T& MyArrayList<T>::back() {
    return data[curSize - 1];
}

template<typename T>
const T& MyArrayList<T>::back() const {
    return data[curSize - 1];
}

template<typename T>
int MyArrayList<T>::size() const {
    return curSize;
}

template<typename T>
void MyArrayList<T>::push(T value, int index) {
    if (index < 0 || index > curSize) throw std::out_of_range("Index out of range");
    if (curSize == maxSize) grow();

    for (int i = curSize; i > index; --i)
        data[i] = std::move(data[i - 1]);

    data[index] = std::move(value);
    ++curSize;
}

template<typename T>
void MyArrayList<T>::push_front(T value) {
    push(value, 0);
}

template<typename T>
void MyArrayList<T>::push_back(T value) {
    if (curSize == maxSize) grow();
    data[curSize++] = value;
}

template<typename T>
void MyArrayList<T>::pop(int index) {
    if (index < 0 || index >= curSize) throw std::out_of_range("Index out of range");

    for (int i = index; i + 1 < curSize; ++i)
        data[i] = std::move(data[i + 1]);

    --curSize;
}

template<typename T>
void MyArrayList<T>::pop_back() {
    if (curSize <= 0) throw std::out_of_range("Index out of range");
    data[--curSize].~T();
}

template<typename T>
void MyArrayList<T>::clear() {
    curSize = 0;
}

template<typename T>
T& MyArrayList<T>::operator[](int index) {
    if (index < 0 || index >= curSize) throw std::out_of_range("Index out of range");
    return data[index];
}

template<typename T>
const T& MyArrayList<T>::operator[](int index) const {
    if (index < 0 || index >= curSize) throw std::out_of_range("Index out of range");
    return data[index];
}

template<typename T>
void MyArrayList<T>::grow() {
    int maxSize = curSize == 0 ? 1 : curSize * 2;
    T* newData = new T[maxSize];
    for (int i = 0; i < curSize; ++i)
        newData[i] = std::move(data[i]);
    delete[] data;
    data = newData;
}

template<typename T>
T* MyArrayList<T>::begin() { return data; }

template<typename T>
T* MyArrayList<T>::end() { return data + curSize; }