#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkDebugMemorySystem;
class hkMemoryRouter;
class hkMemorySnapshot;
class hkMemorySystem;
class hkOstream;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkFlags;

class hkMemorySystem {
public:
    struct FrameInfo {
        FrameInfo(int);
        int m_solverBufferSize;  // 0x0
    };
    struct MemoryStatistics {
        struct Entry {
            static void * operator new(unsigned __int64, void *);
            static void operator delete(void *, unsigned __int64);
            static void operator delete(void *, void *);
            hkStringPtr m_allocatorName;  // 0x0
            hkMemoryAllocator::MemoryStatistics m_allocatorStats;  // 0x8
        };
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        hkArray<hkMemorySystem::MemoryStatistics::Entry, hkContainerHeapAllocator> m_entries;  // 0x0
    };
    enum FlagBits {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY,
        FLAG_ALL,
        FLAG_ROUTER = 1,
        FLAG_FRAME,
    };
    typedef hkFlags<hkMemorySystem::FlagBits, int> Flags;
    virtual ~hkMemorySystem();
    virtual hkMemoryRouter * mainInit(const hkMemorySystem::FrameInfo &, hkFlags<hkMemorySystem::FlagBits, int>) = 0;
    virtual hkResult mainQuit(hkFlags<hkMemorySystem::FlagBits, int>) = 0;
    virtual void threadInit(hkMemoryRouter &, const char *, hkFlags<hkMemorySystem::FlagBits, int>) = 0;
    virtual void threadQuit(hkMemoryRouter &, hkFlags<hkMemorySystem::FlagBits, int>) = 0;
    virtual hkResult setHeapSoftLimit(int);
    virtual int getHeapSoftLimit() const;
    virtual bool solverCanAllocSingleBlock(int);
    virtual bool heapCanAllocTotal(int);
    virtual void printStatistics(hkOstream &) const = 0;
    virtual void getMemoryStatistics(hkMemorySystem::MemoryStatistics &) = 0;
    virtual hkMemoryAllocator * getUncachedLockedHeapAllocator() = 0;
    virtual void garbageCollectThread(hkMemoryRouter &);
    virtual void garbageCollectShared();
    virtual void garbageCollect();
    virtual void advanceFrame();
    virtual hkDebugMemorySystem * getDebugInterface();
    virtual hkResult getMemorySnapshot(hkMemorySnapshot &) const;
    virtual hkResult getAllocationCallStack(const void *, unsigned __int64 *, int &, unsigned __int64 &);
    virtual void setHeapScrubValues(unsigned int, unsigned int);
    virtual unsigned int isOk() const;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    static void replaceInstance(hkMemorySystem *);
    static hkMemorySystem & getInstance();
    static hkMemorySystem * getInstancePtr();
protected:
    static hkMemorySystem * s_instance;
};
