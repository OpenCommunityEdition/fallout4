#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssmallblockallocator.local.h"
#include "bscore/imemorystore.h"

class BSSmallBlockAllocator;
class MemoryPoolStats;
struct MemoryStats;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockDefaultPolicy;
namespace BSSmallBlockAllocatorUtil { class UserPoolBase; struct BlockPage; struct FreeBlock; struct Pool; template <int T, class U> class ExternalPoolAllocatorBase; }

namespace BSSmallBlockAllocatorUtil {

struct FreeBlock {
    BSSmallBlockAllocatorUtil::FreeBlock * pNext;  // 0x0
};

struct BlockPage {
    char * QBlockStartAddressExternal();
    BSSmallBlockAllocatorUtil::BlockPage * pLeft;  // 0x0
    BSSmallBlockAllocatorUtil::BlockPage * pRight;  // 0x8
    BSSmallBlockAllocatorUtil::FreeBlock * pBlocks;  // 0x10
    unsigned short TotalElem;  // 0x18
    unsigned short FreeElem;  // 0x1a
};

struct Pool {
private:
    Pool(const BSSmallBlockAllocatorUtil::Pool &);
public:
    Pool();
    ~Pool();
    void RemovePage(BSSmallBlockAllocatorUtil::BlockPage * apPage);
    void AddPageExternal(BSSmallBlockAllocatorUtil::BlockPage * apPage);
    void InsertEmptyPage(BSSmallBlockAllocatorUtil::BlockPage * apPage);
    void InsertNonEmptyPage(BSSmallBlockAllocatorUtil::BlockPage * apPage);
    void * AllocateFromPage(BSSmallBlockAllocatorUtil::BlockPage * apPage);
    bool DeallocateToPage(BSSmallBlockAllocatorUtil::BlockPage * apPage, void * apPtr);
private:
    void AddPage(BSSmallBlockAllocatorUtil::BlockPage * apPage, char * apBuffer);
    void UpdateTotalsFromPage(BSSmallBlockAllocatorUtil::BlockPage * apPage);
    const BSSmallBlockAllocatorUtil::Pool & operator=(const BSSmallBlockAllocatorUtil::Pool &);
public:
    BSSmallBlockAllocatorUtil::BlockPage * pPageList;  // 0x0
    BSSmallBlockAllocatorUtil::BlockPage * pCurrAlloc;  // 0x8
    unsigned int TotalFreeBlocks;  // 0x10
    unsigned int TotalAllocatedBlocks;  // 0x14
    unsigned int TotalBytes;  // 0x18
    unsigned int ElementSize;  // 0x1c
};

template <class T>
class ExternalAllocHelper : public DEPENDENT {
public:
    void * ExternalAlloc(BSSmallBlockAllocatorUtil::Pool & arPool);
    bool ExternalDealloc(void * apPtr, BSSmallBlockAllocatorUtil::Pool & arPool);
};

template <int T, class U>
class ExternalPoolAllocatorBase : private BSSmallBlockAllocatorUtil::ExternalAllocHelper<U>, protected BSSmallBlockAllocatorUtil::Pool {
    // TODO ExternalPoolAllocatorBase: DEPENDENT ExternalPoolAllocatorBase(DEPENDENT)
    // TODO ~ExternalPoolAllocatorBase: DEPENDENT ~ExternalPoolAllocatorBase()
    // TODO QInInitialChunk: DEPENDENT QInInitialChunk(DEPENDENT *)
    // TODO ClearPages: DEPENDENT ClearPages()
    // TODO BaseAllocate: DEPENDENT * BaseAllocate()
    // TODO BaseDeallocate: DEPENDENT BaseDeallocate(DEPENDENT *)
    // TODO pInitialChunkStart: its type differs between instantiations, such as ?
    // TODO pInitialChunkEnd: its type differs between instantiations, such as ?
    // TODO pInitialChunkCurr: its type differs between instantiations, such as ?
    BSSmallBlockAllocatorUtil::FreeBlock * pInitialChunkFreeBlock;
};

template <int T, class U>
class ExternalPoolAllocatorSingleThread : public BSSmallBlockAllocatorUtil::ExternalPoolAllocatorBase<T, U> {
public:
    typedef BSSmallBlockAllocatorUtil::ExternalPoolAllocatorBase<T, U> BaseType;
    // TODO ExternalPoolAllocatorSingleThread: DEPENDENT ExternalPoolAllocatorSingleThread(DEPENDENT)
    // TODO ~ExternalPoolAllocatorSingleThread: DEPENDENT ~ExternalPoolAllocatorSingleThread()
    // TODO Allocate: DEPENDENT * Allocate()
    // TODO Deallocate: DEPENDENT Deallocate(DEPENDENT *)
    // TODO TryDeallocate: DEPENDENT TryDeallocate(DEPENDENT *)
};

class UserPoolBase {
protected:
    virtual ~UserPoolBase();
public:
    void EnableBatchMode();
    void DisableBatchMode();
private:
    UserPoolBase(const BSSmallBlockAllocatorUtil::UserPoolBase &);
protected:
    UserPoolBase(BSSmallBlockAllocator * apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve);
    void * BaseAllocate();
    void BaseDeallocate(void * apPtr);
    bool QHasOwner() const;
    BSSmallBlockAllocatorUtil::Pool & QPool();
private:
    BSSmallBlockAllocatorUtil::UserPoolBase & operator=(const BSSmallBlockAllocatorUtil::UserPoolBase &);
    BSSmallBlockAllocatorUtil::Pool MyPool;  // 0x8
    BSSmallBlockAllocator * pOwner;  // 0x28
    unsigned int InitialReserve;  // 0x30
    unsigned int BatchModeEnableCount;  // 0x34
};

template <int T, class U, class V>
class TLockingUserPool : public BSSmallBlockAllocatorUtil::UserPoolBase, private BSSmallBlockAllocatorUtil::ExternalAllocHelper<U> {
public:
    typedef BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> AutoLockType;
    TLockingUserPool(BSSmallBlockAllocator * apOwner, unsigned int aInitialReserve);
    void * Allocate();
    void Deallocate(void * apPtr);
private:
    BSNonReentrantSpinLock MyLock;
};

}  // namespace BSSmallBlockAllocatorUtil

class BSSmallBlockAllocator : public IMemoryStore {
public:
    struct MegaBlockPage {
        char * BlockPageIndexToBufferAddr(unsigned __int64 aIndex);
        char * BlockPageToBufferAddr(const BSSmallBlockAllocatorUtil::BlockPage * apPage);
        BSSmallBlockAllocatorUtil::BlockPage * AddrToBlockPage(const void * apPtr);
        const BSSmallBlockAllocatorUtil::BlockPage * AddrToBlockPage(const void * apPtr) const;
        BSSmallBlockAllocator::MegaBlockPage * Next();
        BSSmallBlockAllocator::MegaBlockPage * Prev();
        char Mem[2088960];  // 0x0
        `anonymous-namespace'::BlockPageInternal BlockPageA[255];  // 0x1fe000
        BSSmallBlockAllocator::MegaBlockPage * pLeft;  // 0x1fffe0
        BSSmallBlockAllocator::MegaBlockPage * pRight;  // 0x1fffe8
        BSSmallBlockAllocatorUtil::BlockPage * pFreeBlockPages;  // 0x1ffff0
        unsigned short FreeBlockPages;  // 0x1ffff8
        unsigned short NextBlockPageAlloc;  // 0x1ffffa
        bool bDecommitted;  // 0x1ffffc
    };
    struct Pool : public BSSmallBlockAllocatorUtil::Pool {
        Pool();
        BSCriticalSection Lock;  // 0x20
    };
    typedef BSCriticalSection LockType;
    typedef BSAutoLock<BSCriticalSection, BSAutoLockDefaultPolicy> AutoLockType;
    BSSmallBlockAllocator(unsigned int auiReserve, unsigned int auiPrecommit);
    virtual ~BSSmallBlockAllocator();
    virtual void GetMemoryStats(MemoryStats * apStats);
    virtual unsigned __int64 Size(const void * apBlock) const;
    bool GetPoolStats(MemoryPoolStats * apStats, unsigned int auiPoolIndex) const;
    bool GetPoolContextInfo(unsigned int * apInfoDest, unsigned int auiPoolIndex) const;
    unsigned int QTotalPools() const;
    void * QStartAddr() const;
    bool QBlockInStore(const void * apBlock) const;
    void RequestDecommit();
private:
    virtual void * AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual void * TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment);
    virtual void DeallocateAlignImpl(void *& arpFreeBlock);
    virtual bool ContainsBlockImpl(const void * apBlock) const;
    void * BaseAllocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAddPages);
    void * AllocateFromPool(BSSmallBlockAllocatorUtil::Pool & arPool, bool abAddPages);
    void RegisterUserPool(BSSmallBlockAllocatorUtil::UserPoolBase * apPool, unsigned int aInitialReserve);
    void DeallocateToUserPool(BSSmallBlockAllocatorUtil::UserPoolBase & arPool, void * apBlock);
    BSSmallBlockAllocator::MegaBlockPage * AddrToMegaBlockPage(const void * apPtr) const;
    void PopUnusedBlockPages();
    BSSmallBlockAllocatorUtil::BlockPage * AllocBlockPage(char *& arpOutBuffer, bool abAddPages);
    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage * apPage, bool abDecommit);
    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage * apPage, BSSmallBlockAllocator::MegaBlockPage * apOwner, bool abDecommit);
public:
    static const unsigned int ADDRESS_RANGE;
private:
    BSSmallBlockAllocator::Pool PoolA[64];  // 0x8
    BSCriticalSection Lock;  // 0x1208
    unsigned int AddressSpaceSize;  // 0x1230
    char * pAllocBase;  // 0x1238
    char * pBlockPageCommitMin;  // 0x1240
    char * pBlockPageCommit;  // 0x1248
    BSSmallBlockAllocator::MegaBlockPage * pMegaBlockPageList;  // 0x1250
    BSSmallBlockAllocator::MegaBlockPage * pMegaBlockCurrAlloc;  // 0x1258
    unsigned int TotalFreeBlockPages;  // 0x1260
    bool bAllowDecommits;  // 0x1264
};
