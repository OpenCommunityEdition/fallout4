#pragma once

class hkMemorySnapshot;
struct hkResult;

class hkMemoryAllocator {
public:
    enum MemoryState {
        MEMORY_STATE_OK,
        MEMORY_STATE_OUT_OF_MEMORY,
    };
    struct MemoryStatistics {
        MemoryStatistics();
        static const __int64 INFINITE_SIZE;
        __int64 m_allocated;  // 0x0
        __int64 m_inUse;  // 0x8
        __int64 m_peakInUse;  // 0x10
        __int64 m_available;  // 0x18
        __int64 m_totalAvailable;  // 0x20
        __int64 m_largestBlock;  // 0x28
    };
    struct ExtendedInterface {
        virtual ~ExtendedInterface();
        virtual void garbageCollect() = 0;
        virtual void incrementalGarbageCollect(int) = 0;
        virtual hkResult setMemorySoftLimit(unsigned __int64) = 0;
        virtual unsigned __int64 getMemorySoftLimit() const = 0;
        virtual bool canAllocTotal(int) = 0;
        virtual hkResult walkMemory(void (*)(void *, unsigned __int64, bool, int, void *), void *) = 0;
        virtual unsigned __int64 getApproxTotalAllocated() const = 0;
        virtual void setScrubValues(unsigned int, unsigned int) = 0;
        virtual int addToSnapshot(hkMemorySnapshot &, int) = 0;
    };
    typedef void (*MemoryWalkCallback)(void *, unsigned __int64, bool, int, void *);
    virtual ~hkMemoryAllocator();
    virtual void * blockAlloc(int) = 0;
    virtual void blockFree(void *, int) = 0;
    virtual void * bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void * bufRealloc(void *, int, int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const = 0;
    virtual int getAllocatedSize(const void *, int) const = 0;
    virtual void resetPeakMemoryStatistics();
    virtual hkMemoryAllocator::ExtendedInterface * getExtendedInterface();
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
};
