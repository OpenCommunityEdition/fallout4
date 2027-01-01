#pragma once

template <class T, int U>
class Stack {
public:
    Stack() { top = -1; }
    void push(T c) { items[++top] = c; }
    T pop() { return items[top--]; }
    int empty() { return top == -1; }
    int full() { return top + 1 == U; }
    void reset() { top = -1; }
private:
    T items[U];
    int top;
};
