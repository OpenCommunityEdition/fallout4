#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkDebugMemorySystem;
class hkMemoryRouter;
class hkMemorySnapshot;
class hkMemorySystem;
class hkOstream;
struct hkContainerHeapAllocator;
struct hkResult;
template <class BITS, class STORAGE> class hkFlags;

class hkMemorySystem {
public:
    struct FrameInfo {
        FrameInfo(int);
        int m_solverBufferSize;
    };
    struct MemoryStatistics {
        struct Entry {
            HK_DECLARE_PLACEMENT_ALLOCATOR();
            hkStringPtr m_allocatorName;
            hkMemoryAllocator::MemoryStatistics m_allocatorStats;
        };
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        hkArray<MemoryStatistics::Entry, hkContainerHeapAllocator> m_entries;
    };
    enum FlagBits {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY,
        FLAG_ALL,
        FLAG_ROUTER = 1,
        FLAG_FRAME,
    };
    typedef hkFlags<FlagBits, int> Flags;
    virtual ~hkMemorySystem();
    virtual hkMemoryRouter *mainInit(const FrameInfo &, hkFlags<FlagBits, int>) = 0;
    virtual hkResult mainQuit(hkFlags<FlagBits, int>) = 0;
    virtual void threadInit(hkMemoryRouter &, const char *, hkFlags<FlagBits, int>) = 0;
    virtual void threadQuit(hkMemoryRouter &, hkFlags<FlagBits, int>) = 0;
    virtual hkResult setHeapSoftLimit(int);
    virtual int getHeapSoftLimit() const;
    virtual bool solverCanAllocSingleBlock(int);
    virtual bool heapCanAllocTotal(int);
    virtual void printStatistics(hkOstream &) const = 0;
    virtual void getMemoryStatistics(MemoryStatistics &) = 0;
    virtual hkMemoryAllocator *getUncachedLockedHeapAllocator() = 0;
    virtual void garbageCollectThread(hkMemoryRouter &);
    virtual void garbageCollectShared();
    virtual void garbageCollect();
    virtual void advanceFrame() {}
    virtual hkDebugMemorySystem *getDebugInterface() { return 0; }
    virtual hkResult getMemorySnapshot(hkMemorySnapshot &snapshot) const { return HK_FAILURE; }
    virtual hkResult getAllocationCallStack(const void *obj, unsigned __int64 *callStack, int &callStackSize, unsigned __int64 &allocSize) {
        return HK_FAILURE;
    }

    virtual void setHeapScrubValues(unsigned int allocValue, unsigned int freeValue) {}
    virtual unsigned int isOk() const { return 1; }
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static void replaceInstance(hkMemorySystem *);
    static hkMemorySystem &getInstance();
    static hkMemorySystem *getInstancePtr();
protected:
    static hkMemorySystem *s_instance;
};
