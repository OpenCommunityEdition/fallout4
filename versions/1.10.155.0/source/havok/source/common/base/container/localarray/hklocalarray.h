#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
struct hkContainerHeapAllocator;

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkLocalArray(int capacity);
    void assertNotResized();
    hkBool wasReallocated() const;
    ~hkLocalArray();
    // TODO m_localMemory: its type differs between instantiations, such as ?
    int m_initialCapacity;
};
