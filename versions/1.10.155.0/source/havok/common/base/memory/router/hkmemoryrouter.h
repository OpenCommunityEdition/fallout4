#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"

class hkMemoryRouter {
public:
    typedef hkLifoAllocator Stack;
    typedef hkMemoryAllocator Allocator;
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static void replaceInstance(hkMemoryRouter *);
    static hkMemoryRouter &getInstance() { return *s_memoryRouter.getData(); }
    static hkMemoryRouter *getInstancePtr() { return s_memoryRouter.getData(); }
    hkMemoryRouter();
    void resetPeakMemoryStatistics();
    hkLifoAllocator &stack() { return m_stack; }
    hkMemoryAllocator &temp() { return *m_temp; }
    void setTemp(hkMemoryAllocator *a) { m_temp = a; }
    hkMemoryAllocator &heap() { return *m_heap; }
    void setHeap(hkMemoryAllocator *a) { m_heap = a; }
    hkMemoryAllocator &debug() { return *m_debug; }
    void setDebug(hkMemoryAllocator *a) { m_debug = a; }
    hkMemoryAllocator &solver() { return *m_solver; }
    void setSolver(hkMemoryAllocator *a) { m_solver = a; }
    void *getUserData() const { return m_userData; }
    unsigned int *getRefObjectLocalStore() { return &m_refObjLocalStore; }
    const unsigned int *getRefObjectLocalStore() const { return &m_refObjLocalStore; }
    void setUserData(void *p) { m_userData = p; }
    static void *alignedAlloc(hkMemoryAllocator &, int, int);
    static void alignedFree(hkMemoryAllocator &, void *);
    static void *easyAlloc(hkMemoryAllocator &, int);
    static unsigned __int64 getEasyAllocSize(hkMemoryAllocator &, const void *);
    static const void *getEasyAllocStartAddress(hkMemoryAllocator &, const void *);
    static void easyFree(hkMemoryAllocator &, void *);
protected:
    static hkThreadLocalData<hkMemoryRouter *> s_memoryRouter;
    hkLifoAllocator m_stack;
    hkMemoryAllocator *m_temp;
    hkMemoryAllocator *m_heap;
    hkMemoryAllocator *m_debug;
    hkMemoryAllocator *m_solver;
    void *m_userData;
    unsigned int m_refObjLocalStore;
};

template <class T>
inline T *hkAllocate(int n, int) {
    return static_cast<T *>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), n * sizeof(T)));
}

template <class T>
inline void hkDeallocate(T *ptr) {
    hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), ptr);
}

template <class T>
inline T *hkAlignedAllocate(int align, int n, int) {
    return static_cast<T *>(hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), n * sizeof(T), align));
}

template <class T>
inline void hkAlignedDeallocate(T *ptr) {
    hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), ptr);
}

template <class T>
inline T *hkAllocateChunk(int n, int) {
    return static_cast<T *>(hkMemoryRouter::getInstance().heap().blockAlloc(n * sizeof(T)));
}

template <class T>
inline void hkDeallocateChunk(T *ptr, int n, int) {
    hkMemoryRouter::getInstance().heap().blockFree(ptr, n * sizeof(T));
}

// Memory of the stack of this thread, in whole cache lines. It is given back in the reverse order.
template <class T>
inline T *hkAllocateStack(int n, const char * = 0) {
    return static_cast<T *>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * sizeof(T) + 127) & ~127));
}

template <class T>
inline void hkDeallocateStack(T *p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * sizeof(T) + 127) & ~127);
}

// The stack of the thread has nothing to give back here.
template <class T>
inline bool hkShrinkAllocatedStack(T *ptr, int numUsed) {
    return false;
}

// hkMemTempBlockAlloc, hkMemHeapBufFree and so on: one set for every allocator of the router.
#define HK_DECLARE_MEMORY_FUNCTIONS(NAME, ALLOCATOR)                                       \
    template <class T>                                                                     \
    inline T *hkMem##NAME##BlockAlloc(int n) {                                             \
        return hkMemoryRouter::getInstance().ALLOCATOR()._blockAlloc<T>(n);                \
    }                                                                                      \
    template <class T>                                                                     \
    inline void hkMem##NAME##BlockFree(T *p, int n) {                                      \
        hkMemoryRouter::getInstance().ALLOCATOR()._blockFree<T>(p, n);                     \
    }                                                                                      \
    template <class T>                                                                     \
    inline T *hkMem##NAME##BufAlloc(int &n) {                                              \
        return hkMemoryRouter::getInstance().ALLOCATOR()._bufAlloc<T>(n);                  \
    }                                                                                      \
    template <class T>                                                                     \
    inline void hkMem##NAME##BufFree(T *p, int n) {                                        \
        hkMemoryRouter::getInstance().ALLOCATOR()._bufFree<T>(p, n);                       \
    }

HK_DECLARE_MEMORY_FUNCTIONS(Temp, temp)
HK_DECLARE_MEMORY_FUNCTIONS(Debug, debug)
HK_DECLARE_MEMORY_FUNCTIONS(Heap, heap)
HK_DECLARE_MEMORY_FUNCTIONS(Solver, solver)

#undef HK_DECLARE_MEMORY_FUNCTIONS

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/algorithm/sort/hksort.h"
