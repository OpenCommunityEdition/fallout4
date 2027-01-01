#pragma once
#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"

class hkMemoryAllocator;
class hkMemoryRouter;
template <class T> class hkThreadLocalData;

class hkMemoryRouter {
public:
    typedef hkLifoAllocator Stack;
    typedef hkMemoryAllocator Allocator;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    static void replaceInstance(hkMemoryRouter *);
    static hkMemoryRouter & getInstance();
    static hkMemoryRouter * getInstancePtr();
    hkMemoryRouter();
    void resetPeakMemoryStatistics();
    hkLifoAllocator & stack();
    hkMemoryAllocator & temp();
    void setTemp(hkMemoryAllocator * a);
    hkMemoryAllocator & heap();
    void setHeap(hkMemoryAllocator * a);
    hkMemoryAllocator & debug();
    void setDebug(hkMemoryAllocator * a);
    hkMemoryAllocator & solver();
    void setSolver(hkMemoryAllocator * a);
    void * getUserData() const;
    unsigned int * getRefObjectLocalStore();
    const unsigned int * getRefObjectLocalStore() const;
    void setUserData(void * p);
    static void * alignedAlloc(hkMemoryAllocator &, int, int);
    static void alignedFree(hkMemoryAllocator &, void *);
    static void * easyAlloc(hkMemoryAllocator &, int);
    static unsigned __int64 getEasyAllocSize(hkMemoryAllocator &, const void *);
    static const void * getEasyAllocStartAddress(hkMemoryAllocator &, const void *);
    static void easyFree(hkMemoryAllocator &, void *);
protected:
    static hkThreadLocalData<hkMemoryRouter *> s_memoryRouter;
    hkLifoAllocator m_stack;  // 0x0
    hkMemoryAllocator * m_temp;  // 0x50
    hkMemoryAllocator * m_heap;  // 0x58
    hkMemoryAllocator * m_debug;  // 0x60
    hkMemoryAllocator * m_solver;  // 0x68
    void * m_userData;  // 0x70
    unsigned int m_refObjLocalStore;  // 0x78
};
