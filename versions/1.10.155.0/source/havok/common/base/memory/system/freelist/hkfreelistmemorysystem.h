#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/recall/hkrecallallocator.h"
#include "havok/common/base/memory/allocator/solver/hksolverallocator.h"
#include "havok/common/base/memory/allocator/thread/hkthreadmemory.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/system/hkmemorysystem.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMemorySnapshot;
class hkOstream;
struct hkResult;
template <class BITS, class STORAGE> class hkFlags;

class hkFreeListMemorySystem : public hkMemorySystem {
public:
    enum SetupFlags {
        USE_LIFO_ALLOCATOR_FOR_TEMP = 1,
        USE_SOLVER_ALLOCATOR_FOR_LIFO_SLABS,
        USE_THREAD_MEMORY = 4,
        DEFAULT_SETUP_FLAGS,
    };
    struct ThreadData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ThreadData);
        ThreadData();
        hkThreadMemory m_heapThreadMemory;
        hkMemoryRouter *m_memoryRouter;
        const char *m_name;
        hkBool m_inUse;
    };
    hkFreeListMemorySystem(hkMemoryAllocator *, hkMemoryAllocator *, hkMemoryAllocator::ExtendedInterface *, SetupFlags);
    virtual ~hkFreeListMemorySystem();
    virtual hkMemoryRouter *mainInit(const hkMemorySystem::FrameInfo &, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual hkResult mainQuit(hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void threadInit(hkMemoryRouter &, const char *, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void threadQuit(hkMemoryRouter &, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void garbageCollectThread(hkMemoryRouter &);
    virtual void garbageCollectShared();
    hkMemoryAllocator *getAllocator();
    virtual void printStatistics(hkOstream &) const;
    virtual void getMemoryStatistics(hkMemorySystem::MemoryStatistics &);
    virtual hkResult getMemorySnapshot(hkMemorySnapshot &) const;
    virtual hkResult setHeapSoftLimit(int);
    virtual int getHeapSoftLimit() const;
    virtual bool solverCanAllocSingleBlock(int);
    virtual bool heapCanAllocTotal(int);
    virtual hkMemoryAllocator *getUncachedLockedHeapAllocator();
    virtual void setHeapScrubValues(unsigned int, unsigned int);
protected:
    hkMemoryAllocator *m_systemAllocator;
    hkMemorySystem::FrameInfo m_frameInfo;
    hkMemoryAllocator *m_heapAllocator;
    hkMemoryAllocator::ExtendedInterface *m_heapExtended;
    hkRecallAllocator m_debugAllocator;
    hkMemoryRouter m_mainRouter;
    hkSolverAllocator m_solverAllocator;
    ThreadData m_threadData[64];
    hkCriticalSection m_threadDataLock;
    int m_flags;
};
