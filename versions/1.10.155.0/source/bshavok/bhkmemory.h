#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstlocklessqueue.h"
#include "bshavok/bhkthreadmemorysource.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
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
    bool QIsRootBlock(const hkBlockStreamBase::Block *apBlock) const { return apBlock >= pRootBlocks && apBlock < pRootBlocks + BLOCK_SIZE; }
public:
    bhkBlockStreamAllocator();
    virtual ~bhkBlockStreamAllocator() {
        hkAlignedDeallocate(pBlockQueue);
        hkAlignedDeallocate(pRootBlocks);
    }
    virtual void blockAllocBatch(hkBlockStreamBase::Block **apBlocksOutA, int ainBlocks);
    virtual void blockFreeBatch(hkBlockStreamBase::Block **apBlocksA, int ainBlocks);
    virtual int getBytesUsed() const { return iAllocatedBytes; }
    virtual int getMaxBytesUsed() const { return iMaxAllocatedBytes; }
    virtual int getCapacity() const {
        return static_cast<unsigned int>(pBlockQueue->GetNumElements()) * sizeof(hkBlockStreamBase::Block) + iAllocatedBytes;
    }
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

template <int BLOCK_SIZE>
bhkBlockStreamAllocator<BLOCK_SIZE>::bhkBlockStreamAllocator() : pRootBlocks(nullptr), pFreeRootBlocks(nullptr), iAllocatedBytes(0), iMaxAllocatedBytes(0), iNonRootsOnQueue(0) {
    pBlockQueue = ::new (hkAlignedAllocate<QueueType>(128, 1, 0)) QueueType;
    pRootBlocks = hkAlignedAllocate<hkBlockStreamBase::Block>(128, BLOCK_SIZE, 0);
    for (int i = 0; i < BLOCK_SIZE; ++i)
        pBlockQueue->Add(pRootBlocks + i);
}

template <int BLOCK_SIZE>
void bhkBlockStreamAllocator<BLOCK_SIZE>::blockAllocBatch(hkBlockStreamBase::Block **apBlocksOutA, int ainBlocks) {
    if (ainBlocks <= 0)
        return;

    int iout = 0;
    int iallocatedNonRoots = 0;
    while (ainBlocks > 0 && (apBlocksOutA[iout] = pBlockQueue->Next()) != nullptr) {
        --ainBlocks;
        iallocatedNonRoots += !QIsRootBlock(apBlocksOutA[iout]);
        apBlocksOutA[iout]->m_next = nullptr;
        ++iout;
    }
    if (ainBlocks > 0) {
        if (pFreeRootBlocks) {
            BSAutoLock<BSNonReentrantSpinLock> lock(FreeRootBlocksProtect);
            while (pFreeRootBlocks && ainBlocks > 0) {
                apBlocksOutA[iout] = pFreeRootBlocks;
                pFreeRootBlocks = pFreeRootBlocks->m_next;
                apBlocksOutA[iout]->m_next = nullptr;
                ++iout;
                --ainBlocks;
            }
        }
        while (ainBlocks > 0) {
            --ainBlocks;
            apBlocksOutA[iout] = hkAlignedAllocate<hkBlockStreamBase::Block>(128, 1, 0);
            ++iout;
        }
    }

    if (iallocatedNonRoots)
        BSAtomicSubtract(&iNonRootsOnQueue, iallocatedNonRoots);

    const int itoadd = iout * sizeof(hkBlockStreamBase::Block);
    const int itotal = BSAtomicAdd(&iAllocatedBytes, itoadd) + itoadd;
    int iwitness = iMaxAllocatedBytes;
    while (itotal > iwitness) {
        const int iseen = BSAtomicCompareExchange(&iMaxAllocatedBytes, iwitness, itotal);
        if (iseen == iwitness)
            break;
        iwitness = iseen;
    }
}

template <int BLOCK_SIZE>
void bhkBlockStreamAllocator<BLOCK_SIZE>::blockFreeBatch(hkBlockStreamBase::Block **apBlocksA, int ainBlocks) {
    int iin = 0;
    int ifreedNonRoots = 0;
    hkBlockStreamBase::Block *proots = nullptr;
    while (ainBlocks && pBlockQueue->TryAdd(apBlocksA[iin])) {
        ifreedNonRoots += !QIsRootBlock(apBlocksA[iin]);
        --ainBlocks;
        ++iin;
    }
    while (ainBlocks) {
        --ainBlocks;
        if (QIsRootBlock(apBlocksA[iin])) {
            apBlocksA[iin]->m_next = proots;
            proots = apBlocksA[iin];
        } else {
            hkAlignedDeallocate(apBlocksA[iin]);
        }
        ++iin;
    }
    if (proots) {
        BSAutoLock<BSNonReentrantSpinLock> lock(FreeRootBlocksProtect);
        do {
            hkBlockStreamBase::Block *pnext = proots->m_next;
            proots->m_next = pFreeRootBlocks;
            pFreeRootBlocks = proots;
            proots = pnext;
        } while (proots);
    }

    if (ifreedNonRoots)
        BSAtomicAdd(&iNonRootsOnQueue, ifreedNonRoots);
    BSAtomicSubtract(&iAllocatedBytes, static_cast<int>(iin * sizeof(hkBlockStreamBase::Block)));
}

template <int BLOCK_SIZE>
void bhkBlockStreamAllocator<BLOCK_SIZE>::freeAllRemainingAllocations() {
    hkBlockStreamBase::Block *proots = nullptr;
    int iroots = 0;
    if (iNonRootsOnQueue > 0) {
        int ifoundNonRoots = 0;
        while (hkBlockStreamBase::Block *pblock = pBlockQueue->Next()) {
            if (QIsRootBlock(pblock)) {
                pblock->m_next = proots;
                proots = pblock;
                ++iroots;
            } else {
                hkAlignedDeallocate(pblock);
                ++ifoundNonRoots;
            }
        }
        BSAtomicSubtract(&iNonRootsOnQueue, ifoundNonRoots);
    }
    if (iroots) {
        // Back to the queue. What has no place there stays in the list.
        hkBlockStreamBase::Block *pcurr = proots;
        hkBlockStreamBase::Block **pproots = &proots;
        do {
            hkBlockStreamBase::Block *pnext = pcurr->m_next;
            if (pBlockQueue->TryAdd(pcurr))
                *pproots = pnext;
            else
                pproots = &pcurr->m_next;
            pcurr = pnext;
        } while (--iroots);
        if (proots) {
            BSAutoLock<BSNonReentrantSpinLock> lock(FreeRootBlocksProtect);
            do {
                hkBlockStreamBase::Block *pnext = proots->m_next;
                proots->m_next = pFreeRootBlocks;
                pFreeRootBlocks = proots;
                proots = pnext;
            } while (proots);
        }
    } else if (pFreeRootBlocks) {
        BSAutoLock<BSNonReentrantSpinLock> lock(FreeRootBlocksProtect);
        hkBlockStreamBase::Block *pcurr = pFreeRootBlocks;
        bool badded = true;
        while (pcurr && badded) {
            hkBlockStreamBase::Block *pnext = pcurr->m_next;
            badded = pBlockQueue->TryAdd(pcurr);
            if (badded == true)
                pcurr = pnext;
        }
        pFreeRootBlocks = pcurr;
    }
}

template <int BLOCK_SIZE>
void bhkBlockStreamAllocator<BLOCK_SIZE>::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &statsOut) const {
    statsOut.m_allocated = getCapacity();
    statsOut.m_inUse = iAllocatedBytes;
    statsOut.m_peakInUse = iMaxAllocatedBytes;
    statsOut.m_available = getCapacity() - iAllocatedBytes;
    statsOut.m_totalAvailable = getCapacity();
    statsOut.m_largestBlock = sizeof(hkBlockStreamBase::Block);
}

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
