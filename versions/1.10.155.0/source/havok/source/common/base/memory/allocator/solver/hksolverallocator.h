#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

namespace hkTrait { template <int T> struct TraitBool; }

class hkSolverAllocator : public hkMemoryAllocator {
public:
    struct Element {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        char * getEnd();
        char * m_start;  // 0x0
        int m_size;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkSolverAllocator();
    void setBuffer(void *, int);
    virtual ~hkSolverAllocator();
    virtual void * blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void * bufAlloc(int &);
    virtual void bufFree(void *, int);
    bool canAllocSingleBlock(int);
    int getBufferSize() const;
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
private:
    void * allocate(int &, bool);
public:
    char * m_bufferStart;  // 0x8
    char * m_bufferEnd;  // 0x10
    char * m_currentEnd;  // 0x18
    int m_numAllocatedBlocks;  // 0x20
    unsigned __int64 m_peakUse;  // 0x28
    hkArrayBase<hkSolverAllocator::Element> m_freeElems;  // 0x30
    hkSolverAllocator::Element m_elemsBuf[64];  // 0x40
    hkCriticalSection m_criticalSection;  // 0x440
};
