#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/memory/allocator/recall/hkrecallallocator.h"
#include "havok/source/common/base/memory/allocator/solver/hksolverallocator.h"
#include "havok/source/common/base/memory/allocator/thread/hkthreadmemory.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkMemorySnapshot;
class hkOstream;
struct hkResult;
template <class T, class U> class hkFlags;

class hkFreeListMemorySystem : public hkMemorySystem {
public:
    enum SetupFlags {
        USE_LIFO_ALLOCATOR_FOR_TEMP = 1,
        USE_SOLVER_ALLOCATOR_FOR_LIFO_SLABS,
        USE_THREAD_MEMORY = 4,
        DEFAULT_SETUP_FLAGS,
    };
    struct ThreadData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ThreadData();
        hkThreadMemory m_heapThreadMemory;  // 0x0
        hkMemoryRouter * m_memoryRouter;  // 0x1b8
        const char * m_name;  // 0x1c0
        hkBool m_inUse;  // 0x1c8
    };
    hkFreeListMemorySystem(hkMemoryAllocator *, hkMemoryAllocator *, hkMemoryAllocator::ExtendedInterface *, hkFreeListMemorySystem::SetupFlags);
    virtual ~hkFreeListMemorySystem();
    virtual hkMemoryRouter * mainInit(const hkMemorySystem::FrameInfo &, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual hkResult mainQuit(hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void threadInit(hkMemoryRouter &, const char *, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void threadQuit(hkMemoryRouter &, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void garbageCollectThread(hkMemoryRouter &);
    virtual void garbageCollectShared();
    hkMemoryAllocator * getAllocator();
    virtual void printStatistics(hkOstream &) const;
    virtual void getMemoryStatistics(hkMemorySystem::MemoryStatistics &);
    virtual hkResult getMemorySnapshot(hkMemorySnapshot &) const;
    virtual hkResult setHeapSoftLimit(int);
    virtual int getHeapSoftLimit() const;
    virtual bool solverCanAllocSingleBlock(int);
    virtual bool heapCanAllocTotal(int);
    virtual hkMemoryAllocator * getUncachedLockedHeapAllocator();
    virtual void setHeapScrubValues(unsigned int, unsigned int);
protected:
    hkMemoryAllocator * m_systemAllocator;  // 0x8
    hkMemorySystem::FrameInfo m_frameInfo;  // 0x10
    hkMemoryAllocator * m_heapAllocator;  // 0x18
    hkMemoryAllocator::ExtendedInterface * m_heapExtended;  // 0x20
    hkRecallAllocator m_debugAllocator;  // 0x28
    hkMemoryRouter m_mainRouter;  // 0x98
    hkSolverAllocator m_solverAllocator;  // 0x118
    hkFreeListMemorySystem::ThreadData m_threadData[64];  // 0x580
    hkCriticalSection m_threadDataLock;  // 0x7980
    int m_flags;  // 0x79a8
};
