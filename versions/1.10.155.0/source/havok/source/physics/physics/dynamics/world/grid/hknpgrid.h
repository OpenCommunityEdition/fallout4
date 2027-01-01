#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;

template <class T>
class hknpGrid {
public:
    typedef T Type;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpGrid();
    void setSize(int);
    int getSize();
    void clearGrid();
    void setInvalid();
    bool isEmpty() const;
    T & operator[](int);
    const T & operator[](int) const;
    hkArray<T, hkContainerHeapAllocator> m_entries;
};

struct hknpIdxRange {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpIdxRange(int, int);
    hknpIdxRange();
    void clearRange();
    bool isEmpty() const;
    int m_start;  // 0x0
    int m_numElements;  // 0x4
};
