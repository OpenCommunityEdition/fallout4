#pragma once

template <class T, int U>
class Stack {
public:
    Stack();
    void push(T c);
    T pop();
    int empty();
    int full();
    void reset();
private:
    T items[U];
    int top;
};
