#include "stackClass.h"

template <typename T>
void Stack<T>::allocatesize(int v)
{
    size = v;
    ptr = new T[size];
}

template <typename T>
void Stack<T>::push(T value)
{
    if (top == size - 1)
    {
        cout << "Overflow" << endl;
        return;
    }
    top++;
    ptr[top] = value;
}

template <typename T>
T Stack<T>::pop()
{
    if (top == -1)
    {
        cout << "Stack empty" << endl;
    }
    T value = ptr[top];
    top--;
    return value;
}

template <typename T>
void Stack<T>::display()
{
    if (top == -1)
    {
        cout << "Stack empty" << endl;
        return;
    }
    cout << "Stack elements: ";
    for (int i = top; i >= 0; i--)
    {
        cout << ptr[i] << " ";
    }
    cout << endl;
}

template class Stack<int>;