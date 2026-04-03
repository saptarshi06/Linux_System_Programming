#ifndef STACKCLASS_H
#define STACKCLASS_H

#include <iostream>
using namespace std;

template <typename T>
class Stack
{
private:
    T *ptr;
    int size, top;
public:
    Stack(){
        top = -1;
    }
    void allocatesize(int v);
    void push(T value);
    T pop();
    void display();
};

#endif