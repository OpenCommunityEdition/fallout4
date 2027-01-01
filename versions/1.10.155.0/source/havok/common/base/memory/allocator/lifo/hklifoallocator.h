#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkLifoAllocator : public hkMemoryAllocator {
public:
    class Implementation {
    public:
        struct NonLifoFree {
            void * start;  // 0x0
            void * end;  // 0x8
            int slabIndex;  // 0x10
        };
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        Implementation();
        hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree> m_nonLifoFrees;  // 0x0
        hkArrayBase<void *> m_slabPtrs;  // 0x10
        int m_numExternalAllocations;  // 0x20
    };
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkLifoAllocator(int);
    void init(hkMemoryAllocator *, hkMemoryAllocator *, hkMemoryAllocator *);
    void quit(hkMemoryAllocator **);
    virtual void * blockAlloc(int);
    void * fastBlockAlloc(int numBytesIn);
    virtual void blockFree(void *, int);
    void fastBlockFree(void * p, int numBytesIn);
    virtual void * bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void * bufRealloc(void *, int, int &);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    bool isEmpty() const;
    int numExternalAllocations() const;
protected:
    void * allocateFromNewSlab(int);
    void popNonLifoFrees();
    void slowBlockFree(void *, int);
    void insertNonLifoFree(void *, int);
    hkLifoAllocator::Implementation * m_impl;  // 0x8
    const int m_slabSize;  // 0x10
    void * m_cur;  // 0x18
    void * m_end;  // 0x20
    void * m_firstNonLifoEnd;  // 0x28
    void * m_cachedEmptySlab;  // 0x30
    hkMemoryAllocator * m_slabAllocator;  // 0x38
    hkMemoryAllocator * m_largeAllocator;  // 0x40
    hkMemoryAllocator * m_internalAllocator;  // 0x48
};
