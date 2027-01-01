#pragma once

template <class T> class BSTThreadScrapSTLAllocator;

template <class T>
class BSTThreadScrapSTLAllocator {
public:
    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    typedef T * pointer;
    typedef const T * const_pointer;
    typedef T value_type;
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<T> &);
    BSTThreadScrapSTLAllocator();
};
