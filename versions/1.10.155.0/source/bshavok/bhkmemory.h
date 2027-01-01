#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bshavok/bhkthreadmemorysource.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/memory/allocator/solver/hksolverallocator.h"
#include "havok/source/common/base/memory/allocator/thread/hkthreadmemory.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"

class BSSpinLock;
class bhkMemoryAllocator;
class bhkThreadMemoryRouter;
class hkMemoryAllocator;
class hkOstream;
struct hkResult;
template <class T, class U> class hkFlags;
namespace hkBlockStreamBase { struct Block; }

class bhkThreadMemoryRouter : public BSIntrusiveRefCounted {
    bhkThreadMemoryRouter(const bhkThreadMemoryRouter &);
public:
    bhkThreadMemoryRouter(const BSFixedString & arName, unsigned int auiStackSize, bool abPostponeInit, hkMemorySystem::FlagBits aeMemFlags);
    ~bhkThreadMemoryRouter();
    void Init();
    void Quit();
    const hkMemoryRouter & QRouter() const;
    static void WaitMainInit();
    static void SetMainInit();
private:
    const bhkThreadMemoryRouter & operator=(const bhkThreadMemoryRouter &);
    static const hkMemorySystem::FlagBits eDefaultMemFlags;
    static BSSpinLock LockS;
    hkThreadMemory ThreadMemory;  // 0x8
    hkMemoryRouter Router;  // 0x1c0
    hkMemorySystem::FlagBits eMemFlags;  // 0x240
    BSFixedString Name;  // 0x248
    unsigned int uiStackSize;  // 0x250
    unsigned int iThreadID;  // 0x254
    bool bInit;  // 0x258
};

class bhkMemoryAllocator : public hkMemoryAllocator {
    bhkMemoryAllocator(const bhkMemoryAllocator &);
public:
    bhkMemoryAllocator();
    virtual ~bhkMemoryAllocator();
    virtual void * blockAlloc(int ainBytes);
    virtual void * bufAlloc(int & aiReqNumInOut);
    virtual void blockAllocBatch(void ** apPtrsOut, int aiNumPtrs, int aiBlockSize);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
private:
    const bhkMemoryAllocator & operator=(const bhkMemoryAllocator &);
};

template <int T>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator {
    // TODO typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, DEPENDENT, DEPENDENT> QueueType
    // TODO QIsRootBlock: DEPENDENT QIsRootBlock(const hkBlockStreamBase::Block *)
    // TODO bhkBlockStreamAllocator: DEPENDENT bhkBlockStreamAllocator()
    // TODO ~bhkBlockStreamAllocator: DEPENDENT ~bhkBlockStreamAllocator()
    // TODO blockAllocBatch: DEPENDENT blockAllocBatch(hkBlockStreamBase::Block **, DEPENDENT)
    // TODO blockFreeBatch: DEPENDENT blockFreeBatch(hkBlockStreamBase::Block **, DEPENDENT)
    // TODO getBytesUsed: DEPENDENT getBytesUsed()
    // TODO getMaxBytesUsed: DEPENDENT getMaxBytesUsed()
    // TODO getCapacity: DEPENDENT getCapacity()
    // TODO freeAllRemainingAllocations: DEPENDENT freeAllRemainingAllocations()
    // TODO getMemoryStatistics: DEPENDENT getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &)
    // TODO pBlockQueue: its type differs between instantiations, such as ?
    // TODO iAllocatedBytes: its type differs between instantiations, such as ?
    // TODO iMaxAllocatedBytes: its type differs between instantiations, such as ?
    // TODO iNonRootsOnQueue: its type differs between instantiations, such as ?
    hkBlockStreamBase::Block * pRootBlocks;
    hkBlockStreamBase::Block * pFreeRootBlocks;
    BSNonReentrantSpinLock FreeRootBlocksProtect;
};

class bhkMemorySystem : public hkMemorySystem {
public:
    virtual hkResult walkMemory(void (*)(void *, unsigned __int64, bool, int, void *), void *);
    bhkMemorySystem();
    virtual ~bhkMemorySystem();
    virtual hkMemoryRouter * mainInit(const hkMemorySystem::FrameInfo & arInfo, hkFlags<hkMemorySystem::FlagBits, int> aFlags);
    virtual hkResult mainQuit(hkFlags<hkMemorySystem::FlagBits, int> aFlags);
    virtual void threadInit(hkMemoryRouter &, const char *, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void threadQuit(hkMemoryRouter & arRouter, hkFlags<hkMemorySystem::FlagBits, int> aFlags);
    virtual void printStatistics(hkOstream &) const;
    virtual void getMemoryStatistics(hkMemorySystem::MemoryStatistics &);
    virtual hkMemoryAllocator * getUncachedLockedHeapAllocator();
    virtual bool solverCanAllocSingleBlock(int aiNumBytes);
    virtual bool heapCanAllocTotal(int);
    virtual void garbageCollectThread(hkMemoryRouter & arRouter);
    virtual void garbageCollectShared();
protected:
    bhkThreadMemorySource ThreadMemorySource;  // 0x10
    hkSolverAllocator SolverAllocator;  // 0xf0
    hkThreadMemory MainThreadMemory;  // 0x560
    hkMemoryRouter MainRouter;  // 0x720
    hkMemorySystem::FrameInfo FrameInfoData;  // 0x7a0
};
