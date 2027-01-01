#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;

template <class T, int N>
class hkFixedInplaceArray {
public:
    typedef T ItemType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFixedInplaceArray);
    hkFixedInplaceArray();
    int getSize() const;
    bool isFull() const;
    void clear();
    int getCapacity() const;
    const T *begin() const;
    T *begin();
    void append(const T *items, int count);
    void setSize(int size);
    void setSizeUnchecked(int);
    hkBool isEmpty() const;
    T &expandOne();
    T *expandBy(int);
    const T &operator[](int i) const;
    T &operator[](int i);
    void pushBack(const T &e);
    void pushBackUnchecked(const T &);
    void popBack();
    void removeAt(int);
    void insertAt(int, const T &);
    const T &back() const;
    T &back();
    int indexOf(const T &v) const;
protected:
    T m_data[N];
    int m_size;
};
