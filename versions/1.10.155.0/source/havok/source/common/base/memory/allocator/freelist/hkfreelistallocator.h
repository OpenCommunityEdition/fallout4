#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfixedsizeallocator.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkBool;
class hkMemorySnapshot;
struct hkResult;

class hkFreeListAllocator : public hkMemoryAllocator, public hkMemoryAllocator::ExtendedInterface {
public:
    struct FreeListCinfo {
        unsigned __int64 m_elementSize;  // 0x0
        unsigned __int64 m_alignment;  // 0x8
        unsigned __int64 m_blockSize;  // 0x10
    };
    struct Cinfo {
        Cinfo();
        void add(unsigned __int64, unsigned __int64, unsigned __int64);
        int findInfoIndex(unsigned __int64) const;
        void removeAt(int);
        unsigned __int64 m_preferedBlockSize;  // 0x0
        int m_numInfos;  // 0x8
        hkFreeListAllocator::FreeListCinfo m_infos[41];  // 0x10
    };
    virtual hkBool isOk() const;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkFreeListAllocator(hkMemoryAllocator *, hkMemoryAllocator::ExtendedInterface *, const hkFreeListAllocator::Cinfo *);
    hkFreeListAllocator();
    virtual ~hkFreeListAllocator();
    void init(hkMemoryAllocator *, hkMemoryAllocator::ExtendedInterface *, const hkFreeListAllocator::Cinfo *);
    virtual void * blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void * bufAlloc(int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    virtual int getAllocatedSize(const void *, int) const;
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual void resetPeakMemoryStatistics();
    virtual void garbageCollect();
    virtual void incrementalGarbageCollect(int);
    virtual hkResult setMemorySoftLimit(unsigned __int64);
    virtual unsigned __int64 getMemorySoftLimit() const;
    virtual bool canAllocTotal(int);
    virtual hkResult walkMemory(void (*)(void *, unsigned __int64, bool, int, void *), void *);
    virtual unsigned __int64 getApproxTotalAllocated() const;
    virtual void setScrubValues(unsigned int, unsigned int);
    virtual int addToSnapshot(hkMemorySnapshot &, int);
    virtual hkMemoryAllocator::ExtendedInterface * getExtendedInterface();
    static void setDefaultCinfo(hkFreeListAllocator::Cinfo &);
    static void setFixedSizeCinfo(unsigned __int64, hkFreeListAllocator::Cinfo &);
protected:
    void _construct(const hkFreeListAllocator::Cinfo *);
    hkFreeList * _newFreeList(unsigned __int64, unsigned __int64, unsigned __int64);
    void _deleteFreeList(hkFreeList *);
    static hkBool _comparePointers(void *, void *);
    bool _hasMemoryAvailable(unsigned __int64);
public:
    static unsigned int s_fillReturnedToUser;
protected:
    hkCriticalSection m_criticalSection;  // 0x10
    unsigned __int64 m_totalBytesInFreeLists;  // 0x38
    unsigned __int64 m_peakInUse;  // 0x40
    hkMemoryAllocator * m_allocator;  // 0x48
    hkMemoryAllocator::ExtendedInterface * m_allocatorExtended;  // 0x50
    hkFixedSizeAllocator m_blockAllocator;  // 0x58
    hkFreeList * m_sizeToFreeList[41];  // 0xd0
    hkFreeList * m_freeLists[41];  // 0x218
    int m_numFreeLists;  // 0x360
    hkFreeList * m_topFreeList;  // 0x368
    hkFreeList * m_lastFreeList;  // 0x370
    hkFreeList m_freeListMemory[41];  // 0x378
    unsigned __int64 m_softLimit;  // 0x1568
    int m_incrementalFreeListIndex;  // 0x1570
};
