#pragma once

#include "MyList.h"

template<typename T>
class MyArrayList : public MyList<T>{
    T* data = nullptr;
    int curSize = 0;
    int maxSize = 0;

public:
    MyArrayList() = default;
    explicit MyArrayList(int);

    T&       front()       override;
    const T& front() const override;
    T&       back()        override;
    const T& back()  const override;
    int      size()  const override;

    void push(T, int)   override;
    void push_front(T)  override;
    void push_back(T)   override;
    void pop(int)       override;
    void pop_back()     override;
    void clear();

    T& operator[](int);
    const T& operator[](int) const;

    T*  begin();
    T*  end();

private:
    void grow();
};

#include "../MyArrayList.cpp"