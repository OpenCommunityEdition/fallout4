#pragma once

class hkOstream;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

struct _addressParams {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkOstream * m_output;  // 0x0
    hkArray<unsigned __int64, hkContainerHeapAllocator> * m_addresses;  // 0x8
    int m_index;  // 0x10
};
