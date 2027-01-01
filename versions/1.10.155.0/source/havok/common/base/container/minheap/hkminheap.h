#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;
template <class T, class OPS> class hkMinHeap;

template <class T>
struct hkMinHeapDefaultOperations {
    static unsigned int lessThan(const T &, const T &);
    static void setIndex(const T &, int);
    static void swap(T &, T &);
    static unsigned int hasIndex(const T &, int);
};

template <class T, class OPS>
class hkMinHeap {
public:
    typedef hkMinHeap<T, OPS> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMinHeap);
    static int getParent(int);
    static int getLeftChild(int);
    static int getRightChild(int);
    void removeEntry(int);
    void addEntry(const T &);
    const T &getEntry(int) const;
    T &getEntry(int);
    void popTop();
    const T &getTop() const;
    unsigned int isEmpty() const;
    int setEntry(int, const T &);
    void clear();
    int upHeap(int);
    int downHeap(int);
    unsigned int isOk() const;
    int getSize() const;
    void reserve(int);
    const hkArray<T, hkContainerHeapAllocator> &getContents() const;
    hkArray<T, hkContainerHeapAllocator> &getContents();
protected:
    int _getSmallerChild(int) const;
    hkArray<T, hkContainerHeapAllocator> m_contents;
};
