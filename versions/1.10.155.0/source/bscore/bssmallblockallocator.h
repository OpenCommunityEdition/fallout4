#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.local.h"
#include "bscore/imemorystore.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSSmallBlockAllocator.h"

class BSSmallBlockAllocator;
class MemoryPoolStats;
struct MemoryStats;

namespace BSSmallBlockAllocatorUtil {

struct FreeBlock {
    BSSmallBlockAllocatorUtil::FreeBlock *pNext;
};

struct BlockPage {
    char *QBlockStartAddressExternal();
    BSSmallBlockAllocatorUtil::BlockPage *pLeft;
    BSSmallBlockAllocatorUtil::BlockPage *pRight;
    BSSmallBlockAllocatorUtil::FreeBlock *pBlocks;
    unsigned short TotalElem;
    unsigned short FreeElem;
};

struct Pool {
private:
    Pool(const BSSmallBlockAllocatorUtil::Pool &);
public:
    Pool();
    ~Pool();
    void RemovePage(BSSmallBlockAllocatorUtil::BlockPage *apPage);
    void AddPageExternal(BSSmallBlockAllocatorUtil::BlockPage *apPage);
    void InsertEmptyPage(BSSmallBlockAllocatorUtil::BlockPage *apPage);
    void InsertNonEmptyPage(BSSmallBlockAllocatorUtil::BlockPage *apPage);
    void *AllocateFromPage(BSSmallBlockAllocatorUtil::BlockPage *apPage);
    bool DeallocateToPage(BSSmallBlockAllocatorUtil::BlockPage *apPage, void *apPtr);
private:
    void AddPage(BSSmallBlockAllocatorUtil::BlockPage *apPage, char *apBuffer);
    void UpdateTotalsFromPage(BSSmallBlockAllocatorUtil::BlockPage *apPage);
    const BSSmallBlockAllocatorUtil::Pool &operator=(const BSSmallBlockAllocatorUtil::Pool &);
public:
    BSSmallBlockAllocatorUtil::BlockPage *pPageList;
    BSSmallBlockAllocatorUtil::BlockPage *pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};

// Pools whose pages come from elsewhere. PageAllocator has the functions Allocate(size) and Deallocate(page).
template <class PageAllocator>
class ExternalAllocHelper : public PageAllocator {
    static const unsigned int uiPageSizeC = 0x2000;

public:
    void *ExternalAlloc(Pool &arPool) {
        BlockPage *pPage;
        if (arPool.TotalFreeBlocks) {
            pPage = arPool.pCurrAlloc;
            if (!pPage || !pPage->FreeElem) {
                pPage = arPool.pPageList;
                BSASSERT(141, pPage->FreeElem, "Head of list should have free blocks.");
            }
        } else {
            char *pMem = static_cast<char *>(PageAllocator::Allocate(uiPageSizeC));
            pPage = reinterpret_cast<BlockPage *>(pMem + uiPageSizeC - sizeof(BlockPage));
            arPool.AddPageExternal(pPage);
        }
        if (pPage)
            return arPool.AllocateFromPage(pPage);
        return nullptr;
    }

    // Returns whether the block was from one of the pages.
    bool ExternalDealloc(void *apPtr, Pool &arPool) {
        BlockPage *pFirst = arPool.pPageList;
        if (pFirst) {
            BlockPage *pPage = pFirst;
            do {
                char *pStart = pPage->QBlockStartAddressExternal();
                if (apPtr >= pStart &&apPtr < pStart + uiPageSizeC) {
                    if (arPool.DeallocateToPage(pPage, apPtr)) {
                        arPool.RemovePage(pPage);
                        PageAllocator::Deallocate(pPage->QBlockStartAddressExternal());
                    }
                    return true;
                }
                pPage = pPage->pRight;
            } while (pPage != pFirst);
        }
        return false;
    }
};

// A pool that starts with one chunk of memory, and has pages for what does not fit in it.
template <int ElemSize, class PageAllocator>
class ExternalPoolAllocatorBase : private ExternalAllocHelper<PageAllocator>, protected Pool {
protected:
    ExternalPoolAllocatorBase(size_t auiInitialSize)
        : pInitialChunkStart(nullptr), pInitialChunkEnd(nullptr), pInitialChunkCurr(nullptr), pInitialChunkFreeBlock(nullptr) {
        ElementSize = ElemSize;
        if (auiInitialSize > ElemSize) {
            pInitialChunkStart = static_cast<char *>(PageAllocator::Allocate(auiInitialSize));
            pInitialChunkCurr = pInitialChunkStart;
            pInitialChunkEnd = pInitialChunkStart + auiInitialSize;
        }
    }

    ~ExternalPoolAllocatorBase() { ClearPages(); }

    bool QInInitialChunk(void *apPtr) const { return apPtr >= pInitialChunkStart &&apPtr < pInitialChunkEnd; }

    void ClearPages() {
        while (pPageList)
            RemovePage(pPageList);
        if (pInitialChunkStart)
            PageAllocator::Deallocate(pInitialChunkStart);
    }

    void *BaseAllocate() {
        if (pInitialChunkFreeBlock) {
            FreeBlock *pBlock = pInitialChunkFreeBlock;
            pInitialChunkFreeBlock = pBlock->pNext;
            return pBlock;
        }
        if (pInitialChunkCurr + ElemSize <= pInitialChunkEnd) {
            char *pBlock = pInitialChunkCurr;
            pInitialChunkCurr += ElemSize;
            return pBlock;
        }
        return this->ExternalAlloc(*this);
    }

    bool BaseDeallocate(void *apPtr) {
        if (QInInitialChunk(apPtr)) {
            FreeBlock *pBlock = static_cast<FreeBlock *>(apPtr);
            pBlock->pNext = pInitialChunkFreeBlock;
            pInitialChunkFreeBlock = pBlock;
            return true;
        }
        return this->ExternalDealloc(apPtr, *this);
    }

private:
    char *pInitialChunkStart;
    char *pInitialChunkEnd;
    char *pInitialChunkCurr;
    FreeBlock *pInitialChunkFreeBlock;
};

template <int ElemSize, class PageAllocator>
class ExternalPoolAllocatorSingleThread : public ExternalPoolAllocatorBase<ElemSize, PageAllocator> {
public:
    typedef ExternalPoolAllocatorBase<ElemSize, PageAllocator> BaseType;

    ExternalPoolAllocatorSingleThread(size_t auiInitialSize) : BaseType(auiInitialSize) {}
    ~ExternalPoolAllocatorSingleThread() {}

    void *Allocate() { return BaseType::BaseAllocate(); }
    void Deallocate(void *apPtr) { BaseType::BaseDeallocate(apPtr); }
    bool TryDeallocate(void *apPtr) { return BaseType::BaseDeallocate(apPtr); }
};

// A pool for one size of elements. Its pages are those of a BSSmallBlockAllocator, if it has one.
class UserPoolBase {
protected:
    virtual ~UserPoolBase();

public:
#ifdef BETAVERSION
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
#endif
    void EnableBatchMode() { BSAtomicIncrement(BatchModeEnableCount); }
    void DisableBatchMode() { BSAtomicDecrement(BatchModeEnableCount); }

private:
    UserPoolBase(const UserPoolBase &);

protected:
    UserPoolBase(BSSmallBlockAllocator *apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve);
    void *BaseAllocate();
    void BaseDeallocate(void *apPtr);
    bool QHasOwner() const { return pOwner != nullptr; }
    Pool &QPool() { return MyPool; }

private:
    UserPoolBase &operator=(const UserPoolBase &);

    Pool MyPool;
    BSSmallBlockAllocator *pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
#ifdef BETAVERSION
    UserPoolBase *pNext;   // the list of all pools
#endif
};

template <int ElemSize, class PageAllocator, class LockType>
class TLockingUserPool : public UserPoolBase, private ExternalAllocHelper<PageAllocator> {
public:
    typedef BSAutoLock<LockType, BSAutoLockDefaultPolicy> AutoLockType;

    TLockingUserPool(BSSmallBlockAllocator *apOwner, unsigned int aInitialReserve) : UserPoolBase(apOwner, ElemSize, aInitialReserve) {}

    void *Allocate() {
        AutoLockType lock(MyLock);
        return QHasOwner() ? BaseAllocate() : this->ExternalAlloc(QPool());
    }

    void Deallocate(void *apPtr) {
        AutoLockType lock(MyLock);
        if (QHasOwner())
            BaseDeallocate(apPtr);
        else
            this->ExternalDealloc(apPtr, QPool());
    }

private:
#ifdef BETAVERSION
    virtual void Lock() { MyLock.Lock(); }
    virtual void Unlock() { MyLock.Unlock(); }

#endif
    LockType MyLock;
};

}  // namespace BSSmallBlockAllocatorUtil

class BSSmallBlockAllocator : public IMemoryStore {
public:
    struct MegaBlockPage {
        char *BlockPageIndexToBufferAddr(unsigned __int64 aIndex);
        char *BlockPageToBufferAddr(const BSSmallBlockAllocatorUtil::BlockPage *apPage);
        BSSmallBlockAllocatorUtil::BlockPage *AddrToBlockPage(const void *apPtr);
        const BSSmallBlockAllocatorUtil::BlockPage *AddrToBlockPage(const void *apPtr) const;
        BSSmallBlockAllocator::MegaBlockPage *Next();
        BSSmallBlockAllocator::MegaBlockPage *Prev();
        char Mem[2088960];
        BlockPageInternal BlockPageA[255];
        BSSmallBlockAllocator::MegaBlockPage *pLeft;
        BSSmallBlockAllocator::MegaBlockPage *pRight;
        BSSmallBlockAllocatorUtil::BlockPage *pFreeBlockPages;
        unsigned short FreeBlockPages;
        unsigned short NextBlockPageAlloc;
        bool bDecommitted;
    };
    struct Pool : public BSSmallBlockAllocatorUtil::Pool {
        Pool();
        BSCriticalSection Lock;
    };
    typedef BSCriticalSection LockType;
    typedef BSAutoLock<BSCriticalSection, BSAutoLockDefaultPolicy> AutoLockType;
    BSSmallBlockAllocator(unsigned int auiReserve, unsigned int auiPrecommit);
    virtual ~BSSmallBlockAllocator();
    virtual void GetMemoryStats(MemoryStats *apStats);
    virtual unsigned __int64 Size(const void *apBlock) const;
#ifdef BETAVERSION
    virtual void WalkBlocks(IMemoryStoreBase::IBlockWalker &arWalker);
    virtual void SetBlockAllocContext(const void *apBlock, MEM_CONTEXT aeContext);
    virtual bool GetBlockAllocContext(const void *apBlock, MEM_CONTEXT &areContext) const;
    virtual void SetBlockAllocCheckPoint(const void *apBlock, unsigned int auiCheckPoint);
    virtual unsigned int GetBlockAllocCheckPoint(const void *apBlock) const;
    virtual void SetBlockAllocStackTrace(const void *apBlock, unsigned int auiStackTrace);
    virtual unsigned int GetBlockAllocStackTrace(const void *apBlock) const;
#endif
    bool GetPoolStats(MemoryPoolStats *apStats, unsigned int auiPoolIndex) const;
    bool GetPoolContextInfo(unsigned int *apInfoDest, unsigned int auiPoolIndex) const;
    unsigned int QTotalPools() const;
    void *QStartAddr() const;
    bool QBlockInStore(const void *apBlock) const;
    void RequestDecommit();
private:
    virtual void *AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual void *TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual void DeallocateAlignImpl(void *&arpFreeBlock);
    virtual bool ContainsBlockImpl(const void *apBlock) const;
    void *BaseAllocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAddPages);
    void *AllocateFromPool(BSSmallBlockAllocatorUtil::Pool &arPool, bool abAddPages);
    void RegisterUserPool(BSSmallBlockAllocatorUtil::UserPoolBase *apPool, unsigned int aInitialReserve);
    void DeallocateToUserPool(BSSmallBlockAllocatorUtil::UserPoolBase &arPool, void *apBlock);
    BSSmallBlockAllocator::MegaBlockPage *AddrToMegaBlockPage(const void *apPtr) const;
    void PopUnusedBlockPages();
    BSSmallBlockAllocatorUtil::BlockPage *AllocBlockPage(char *&arpOutBuffer, bool abAddPages);
    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage *apPage, bool abDecommit);
    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage *apPage, BSSmallBlockAllocator::MegaBlockPage *apOwner, bool abDecommit);
public:
    static const unsigned int ADDRESS_RANGE;
private:
    BSSmallBlockAllocator::Pool PoolA[64];
    BSCriticalSection Lock;
    unsigned int AddressSpaceSize;
    char *pAllocBase;
    char *pBlockPageCommitMin;
    char *pBlockPageCommit;
    BSSmallBlockAllocator::MegaBlockPage *pMegaBlockPageList;
    BSSmallBlockAllocator::MegaBlockPage *pMegaBlockCurrAlloc;
#ifdef BETAVERSION
    BSSmallBlockAllocatorUtil::UserPoolBase *pRegisteredUserPools;
#endif
    unsigned int TotalFreeBlockPages;
    bool bAllowDecommits;
};
