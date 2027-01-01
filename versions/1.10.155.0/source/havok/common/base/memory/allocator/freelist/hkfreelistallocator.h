#pragma once
#include "havok/common/base/memory/allocator/freelist/hkfixedsizeallocator.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"

class hkBool;
class hkMemorySnapshot;
struct hkResult;

class hkFreeListAllocator : public hkMemoryAllocator, public hkMemoryAllocator::ExtendedInterface {
public:
    struct FreeListCinfo {
        unsigned __int64 m_elementSize;
        unsigned __int64 m_alignment;
        unsigned __int64 m_blockSize;
    };
    struct Cinfo {
        Cinfo();
        void add(unsigned __int64, unsigned __int64, unsigned __int64);
        int findInfoIndex(unsigned __int64) const;
        void removeAt(int);
        unsigned __int64 m_preferedBlockSize;
        int m_numInfos;
        FreeListCinfo m_infos[41];
    };
    virtual hkBool isOk() const;
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkFreeListAllocator(hkMemoryAllocator *, hkMemoryAllocator::ExtendedInterface *, const Cinfo *);
    hkFreeListAllocator();
    virtual ~hkFreeListAllocator();
    void init(hkMemoryAllocator *, hkMemoryAllocator::ExtendedInterface *, const Cinfo *);
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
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
    virtual hkMemoryAllocator::ExtendedInterface *getExtendedInterface();
    static void setDefaultCinfo(Cinfo &);
    static void setFixedSizeCinfo(unsigned __int64, Cinfo &);
protected:
    void _construct(const Cinfo *);
    hkFreeList *_newFreeList(unsigned __int64, unsigned __int64, unsigned __int64);
    void _deleteFreeList(hkFreeList *);
    static hkBool _comparePointers(void *, void *);
    bool _hasMemoryAvailable(unsigned __int64);
public:
    static unsigned int s_fillReturnedToUser;
protected:
    hkCriticalSection m_criticalSection;
    unsigned __int64 m_totalBytesInFreeLists;
    unsigned __int64 m_peakInUse;
    hkMemoryAllocator *m_allocator;
    hkMemoryAllocator::ExtendedInterface *m_allocatorExtended;
    hkFixedSizeAllocator m_blockAllocator;
    hkFreeList *m_sizeToFreeList[41];
    hkFreeList *m_freeLists[41];
    int m_numFreeLists;
    hkFreeList *m_topFreeList;
    hkFreeList *m_lastFreeList;
    hkFreeList m_freeListMemory[41];
    unsigned __int64 m_softLimit;
    int m_incrementalFreeListIndex;
};
