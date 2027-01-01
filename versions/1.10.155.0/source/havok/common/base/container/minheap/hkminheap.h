#pragma once
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// How the elements are compared, and a place to note where they are in the heap.
template <class T>
struct hkMinHeapDefaultOperations {
    static unsigned int lessThan(const T &a, const T &b) { return a < b; }
    static void setIndex(const T &a, int index) {}
    static void swap(T &a, T &b) { hkAlgorithm::swap(a, b); }
    static unsigned int hasIndex(const T &a, int index) { return 1; }
};

// The smallest element is always at the top. The children of element i are 2 * i + 1 and 2 * i + 2.
template <class T, class OPS = hkMinHeapDefaultOperations<T> >
class hkMinHeap {
public:
    typedef hkMinHeap<T, OPS> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMinHeap);
    static int getParent(int i) { return (i - 1) >> 1; }
    static int getLeftChild(int i) { return i * 2 + 1; }
    static int getRightChild(int i) { return i * 2 + 2; }
    void removeEntry(int index);
    void addEntry(const T &in);
    const T &getEntry(int i) const { return m_contents[i]; }
    T &getEntry(int i) { return m_contents[i]; }
    void popTop() { removeEntry(0); }
    const T &getTop() const { return m_contents[0]; }
    unsigned int isEmpty() const { return m_contents.getSize() == 0; }
    int setEntry(int index, const T &in);
    void clear() { m_contents.clear(); }
    int upHeap(int index);
    int downHeap(int index);
    unsigned int isOk() const;
    int getSize() const { return m_contents.getSize(); }
    void reserve(int size) { m_contents.reserve(size); }
    const hkArray<T, hkContainerHeapAllocator> &getContents() const { return m_contents; }
    hkArray<T, hkContainerHeapAllocator> &getContents() { return m_contents; }
protected:
    int _getSmallerChild(int index) const;
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

#include "havok/common/base/container/minheap/hkminheap.inl"
