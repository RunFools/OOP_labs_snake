#pragma once

template<typename T>
class MyList {
public:
    virtual T&       front()       = 0;
    virtual const T& front() const = 0;
    virtual T&       back()        = 0;
    virtual const T& back()  const = 0;
    virtual int      size()  const = 0;

    virtual void push(T, int)  = 0;
    virtual void push_front(T) = 0;
    virtual void push_back(T)  = 0;
    virtual void pop(int)      = 0;
    virtual void pop_back()    = 0;
};