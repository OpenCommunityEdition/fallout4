#pragma once

template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue(T aValue);
    T Increment();
    T Decrement();
    T operator++(int);
    T operator++();
    T operator--(int);
    T operator--();
    T Add(T aValue);
    T Sub(T aValue);
    T operator+=(T aValue);
    T operator-=(T);
    T Get() const;
    void Set(T aValue);
    void AtomicSet(T aValue);
    T CAS(T auiExpect, T auiNew);
protected:
    T Value;
};
