#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;
template <class T, class U> class hkMinHeap;

template <class T, class U>
class hkMinHeap {
public:
    typedef hkMinHeap<T, U> ThisType;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO getParent: DEPENDENT getParent(DEPENDENT)
    // TODO getLeftChild: DEPENDENT getLeftChild(DEPENDENT)
    // TODO getRightChild: DEPENDENT getRightChild(DEPENDENT)
    // TODO removeEntry: DEPENDENT removeEntry(DEPENDENT)
    // TODO addEntry: DEPENDENT addEntry(const T &)
    // TODO getEntry: const T & getEntry(DEPENDENT)
    // TODO getEntry: T & getEntry(DEPENDENT)
    // TODO popTop: DEPENDENT popTop()
    const T & getTop() const;
    // TODO isEmpty: DEPENDENT isEmpty()
    // TODO setEntry: DEPENDENT setEntry(DEPENDENT, const T &)
    // TODO clear: DEPENDENT clear()
    // TODO upHeap: DEPENDENT upHeap(DEPENDENT)
    // TODO downHeap: DEPENDENT downHeap(DEPENDENT)
    // TODO isOk: DEPENDENT isOk()
    // TODO getSize: DEPENDENT getSize()
    // TODO reserve: DEPENDENT reserve(DEPENDENT)
    const hkArray<T, hkContainerHeapAllocator> & getContents() const;
    hkArray<T, hkContainerHeapAllocator> & getContents();
    // TODO _getSmallerChild: DEPENDENT _getSmallerChild(DEPENDENT)
protected:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};
