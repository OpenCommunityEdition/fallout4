#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkOstream;
template <class KEY> struct hkMapOperations;

class hkLeakDetectAllocator : public hkMemoryAllocator {
public:
    struct AllocInfo {
        bool operator<(const AllocInfo &) const;
        unsigned __int64 time;
        int traceId;
        int size;
        hkBool isBuf;
    };
    struct Dynamic {
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        Dynamic(hkMemoryAllocator *);
        void quit(hkMemoryAllocator *);
        hkMapBase<unsigned __int64, AllocInfo, hkMapOperations<unsigned __int64> > m_activePointers;
    };
    typedef void (*OutputStringFunc)(const char *, void *);
    typedef hkMapBase<unsigned __int64, AllocInfo, hkMapOperations<unsigned __int64> > MapType;
    void init(hkMemoryAllocator *, hkMemoryAllocator *, void (*)(const char *, void *), void *);
    void quit();
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void *bufRealloc(void *, int, int &);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    void printAllocationsByCallTree(hkOstream &);
protected:
    void *checkedAlloc(unsigned int, int);
    void checkedFree(unsigned int, void *, int);
    void danger(const char *, const void *, const AllocInfo &) const;
    hkStackTracer m_stackTracer;
    hkStackTracer::CallTree m_callTree;
    hkCriticalSection m_criticalSection;
    hkMemoryAllocator *m_childAllocator;
    hkMemoryAllocator *m_debugAllocator;
    void (*m_outputFunc)(const char *, void *);
    void *m_outputFuncArg;
    Dynamic *m_dynamic;
    unsigned __int64 m_inUse;
};
