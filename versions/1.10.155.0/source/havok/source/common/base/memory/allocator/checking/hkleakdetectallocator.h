#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkOstream;
template <class T> struct hkMapOperations;

class hkLeakDetectAllocator : public hkMemoryAllocator {
public:
    struct AllocInfo {
        bool operator<(const hkLeakDetectAllocator::AllocInfo &) const;
        unsigned __int64 time;  // 0x0
        int traceId;  // 0x8
        int size;  // 0xc
        hkBool isBuf;  // 0x10
    };
    struct Dynamic {
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        Dynamic(hkMemoryAllocator *);
        void quit(hkMemoryAllocator *);
        hkMapBase<unsigned __int64, hkLeakDetectAllocator::AllocInfo, hkMapOperations<unsigned __int64> > m_activePointers;  // 0x0
    };
    typedef void (*OutputStringFunc)(const char *, void *);
    typedef hkMapBase<unsigned __int64, hkLeakDetectAllocator::AllocInfo, hkMapOperations<unsigned __int64> > MapType;
    void init(hkMemoryAllocator *, hkMemoryAllocator *, void (*)(const char *, void *), void *);
    void quit();
    virtual void * blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void * bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void * bufRealloc(void *, int, int &);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    void printAllocationsByCallTree(hkOstream &);
protected:
    void * checkedAlloc(unsigned int, int);
    void checkedFree(unsigned int, void *, int);
    void danger(const char *, const void *, const hkLeakDetectAllocator::AllocInfo &) const;
    hkStackTracer m_stackTracer;  // 0x8
    hkStackTracer::CallTree m_callTree;  // 0x10
    hkCriticalSection m_criticalSection;  // 0x30
    hkMemoryAllocator * m_childAllocator;  // 0x58
    hkMemoryAllocator * m_debugAllocator;  // 0x60
    void (*m_outputFunc)(const char *, void *);  // 0x68
    void * m_outputFuncArg;  // 0x70
    hkLeakDetectAllocator::Dynamic * m_dynamic;  // 0x78
    unsigned __int64 m_inUse;  // 0x80
};
