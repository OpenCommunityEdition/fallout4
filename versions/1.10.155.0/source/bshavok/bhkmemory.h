#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bshavok/bhkthreadmemorysource.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/solver/hksolverallocator.h"
#include "havok/common/base/memory/allocator/thread/hkthreadmemory.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/system/hkmemorysystem.h"

class BSSpinLock;
class bhkMemoryAllocator;
class bhkThreadMemoryRouter;
class hkMemoryAllocator;
class hkOstream;
struct hkResult;
template <class T, class U> class hkFlags;
namespace BSTLocklessQueue { template <class T, int U, int V> class PtrMultiProdCons; }
namespace hkBlockStreamBase { struct Block; }

class bhkThreadMemoryRouter : public BSIntrusiveRefCounted {
    bhkThreadMemoryRouter(const bhkThreadMemoryRouter &);
public:
    bhkThreadMemoryRouter(const BSFixedString &arName, unsigned int auiStackSize, bool abPostponeInit, hkMemorySystem::FlagBits aeMemFlags);
    ~bhkThreadMemoryRouter();
    void Init();
    void Quit();
    const hkMemoryRouter &QRouter() const;
    static void WaitMainInit();
    static void SetMainInit();
private:
    const bhkThreadMemoryRouter &operator=(const bhkThreadMemoryRouter &);
    static const hkMemorySystem::FlagBits eDefaultMemFlags;
    static BSSpinLock LockS;
    hkThreadMemory ThreadMemory;
    hkMemoryRouter Router;
    hkMemorySystem::FlagBits eMemFlags;
    BSFixedString Name;
    unsigned int uiStackSize;
    unsigned int iThreadID;
    bool bInit;
};

class bhkMemoryAllocator : public hkMemoryAllocator {
    bhkMemoryAllocator(const bhkMemoryAllocator &);
public:
    bhkMemoryAllocator();
    virtual ~bhkMemoryAllocator() {}
    virtual void *blockAlloc(int ainBytes);
    virtual void *bufAlloc(int &aiReqNumInOut);
    virtual void blockAllocBatch(void **apPtrsOut, int aiNumPtrs, int aiBlockSize);
    virtual void blockFree(void *, int);
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
private:
    const bhkMemoryAllocator &operator=(const bhkMemoryAllocator &);
};

template <int BLOCK_SIZE>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator {
public:
    typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> QueueType;
private:
    bool QIsRootBlock(const hkBlockStreamBase::Block *apBlock) const;
public:
    bhkBlockStreamAllocator();
    virtual ~bhkBlockStreamAllocator() {}
    virtual void blockAllocBatch(hkBlockStreamBase::Block **apBlocksOutA, int ainBlocks);
    virtual void blockFreeBatch(hkBlockStreamBase::Block **apBlocksA, int ainBlocks);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual int getCapacity() const;
    virtual void freeAllRemainingAllocations();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &statsOut) const;
private:
    BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> *pBlockQueue;
    hkBlockStreamBase::Block *pRootBlocks;
    hkBlockStreamBase::Block *pFreeRootBlocks;
    BSNonReentrantSpinLock FreeRootBlocksProtect;
    volatile int iAllocatedBytes;
    volatile int iMaxAllocatedBytes;
    volatile int iNonRootsOnQueue;
};

class bhkMemorySystem : public hkMemorySystem {
public:
    virtual hkResult walkMemory(void (*)(void *, unsigned __int64, bool, int, void *), void *);
    bhkMemorySystem();
    virtual ~bhkMemorySystem();
    virtual hkMemoryRouter *mainInit(const hkMemorySystem::FrameInfo &arInfo, hkFlags<hkMemorySystem::FlagBits, int> aFlags);
    virtual hkResult mainQuit(hkFlags<hkMemorySystem::FlagBits, int> aFlags);
    virtual void threadInit(hkMemoryRouter &, const char *, hkFlags<hkMemorySystem::FlagBits, int>);
    virtual void threadQuit(hkMemoryRouter &arRouter, hkFlags<hkMemorySystem::FlagBits, int> aFlags);
    virtual void printStatistics(hkOstream &) const;
    virtual void getMemoryStatistics(hkMemorySystem::MemoryStatistics &);
    virtual hkMemoryAllocator *getUncachedLockedHeapAllocator();
    virtual bool solverCanAllocSingleBlock(int aiNumBytes);
    virtual bool heapCanAllocTotal(int);
    virtual void garbageCollectThread(hkMemoryRouter &arRouter);
    virtual void garbageCollectShared();
protected:
    __declspec(align(16)) bhkThreadMemorySource ThreadMemorySource;
    __declspec(align(16)) hkSolverAllocator SolverAllocator;
    __declspec(align(16)) hkThreadMemory MainThreadMemory;
    __declspec(align(16)) hkMemoryRouter MainRouter;
    hkMemorySystem::FrameInfo FrameInfoData;
};
