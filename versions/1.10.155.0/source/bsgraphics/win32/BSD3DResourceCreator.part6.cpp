#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d4d770
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request,8192,1>::Add   bstlocklessqueue.h:218
namespace f4m_141d4d780 {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 8192, 0> (PC_PDB_2019): a ring of 8192 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 8192,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 8192, 0>::Add (PC_PDB_2019)
    void BSTLocklessQueue_PtrMultiProdCons_Add(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::BSTLocklessQueue_PtrMultiProdCons_Add(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;
    _mm_mfence();   // publish the element before advancing the end cursor

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace f4m_141d4d780

// @f4 0x141d4d840
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,64,1>::Add   bstlocklessqueue.h:218
namespace f4m_141d4d850 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 64 pointers with separate reserve and publish cursors.
struct LockFreePointerRing141d4d850 {
    void* slots[64];
    char pad200[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_141d4d850(LockFreePointerRing141d4d850* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x3f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x3f] = item;
    _mm_mfence();
    long published = ring->publishIndex;
    while (ring->slots[published & 0x3f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_141d4d850

// @f4 0x141d4d900
// BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo,32768>::Add   bstlocklessqueue.h:112
namespace f4m_141d4d910 {
extern "C" __declspec(dllimport) void Sleep(unsigned long);

struct Ring_141d4d910
{
    void* items[0x8000];            // 0x00000
    volatile uint32_t readIndex;    // 0x40000
    char pad40004[0x7c];
    volatile uint32_t writeIndex;   // 0x40080

    uint32_t Count() const { return ((writeIndex + 1) & 0x7fff) - (readIndex & 0x7fff); }

    void BSTLocklessQueue_PtrSingleProdCons_Add(void* item);
};

void Ring_141d4d910::BSTLocklessQueue_PtrSingleProdCons_Add(void* item)
{
    uint32_t tries = 0;
    while (((writeIndex + 1) & 0x7fff) == (readIndex & 0x7fff))
    {
        if (tries < 10000)
        {
            ++tries;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    items[writeIndex] = item;
    _mm_mfence();
    writeIndex = (writeIndex + 1) & 0x7fff;
}
}   // namespace f4m_141d4d910

// @f4 0x141d4d9c0
// BSSmallBlockAllocatorUtil::TLockingUserPool<80,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141d4d9d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4d9d0
template <>
void* TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4d9d0

// @f4 0x141d4da70
// BSSmallBlockAllocatorUtil::TLockingUserPool<88,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141d4da80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4da80
template <>
void* TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4da80

// @f4 0x141d4db30
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::AllocateBlock   bsd3dresourcecreator.cpp:448
namespace f4m_141d4db40 {
struct StoreBlock;
// src: PC_PDB_2019 RBTNode, Mathisto layout drop edec9b8
struct RBTNode
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppRoot;
    unsigned __int64 uiParentAndBlack;
};
// src: PC_PDB_2019 StoreBlock, Mathisto layout drop edec9b8
struct StoreBlock
{
    RBTNode Addr, Free;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    unsigned int Address, Size;
    unsigned int size() const { return Size & 0x1fffffffu; }
    unsigned int kind() const { return Size & 0x20000000u; }
};
namespace BSD3DResourceCreator { namespace BufferAllocator { class D3DBufferHeap; } }
extern StoreBlock* BufferAllocator_D3DBufferHeap_FindBestBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int, unsigned int);
extern void BufferAllocator_D3DBufferHeap_RemoveFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern StoreBlock* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(void*);
extern void BufferAllocator_D3DBufferHeap_InsertFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern void BSTIntrusiveRBTree_Insert(StoreBlock**, StoreBlock*, StoreBlock**);
namespace BSD3DResourceCreator { namespace BufferAllocator {
class D3DBufferHeap
{
    StoreBlock* pSmallBlockA[16];
    unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    StoreBlock* pFreeList;
    StoreBlock* pActiveList;
    StoreBlock* pLastBlock;
    void* pBuffer;
    unsigned int TotalFree, TotalAllocated;
    StoreBlock* AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment);
};
// src: PC_PDB_2019 0x141d4db40
StoreBlock* D3DBufferHeap::AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment)
{
    const unsigned int alignment = (aAlignment + 255) & ~255u;
    const unsigned int size = (static_cast<unsigned int>(aSize) + 255) & ~255u;
    const unsigned int mask = 0u - alignment;
    const unsigned int extra = alignment - 1;
    StoreBlock* block = BufferAllocator_D3DBufferHeap_FindBestBlock(this, mask, extra, size);
    if (block)
    {
        const unsigned int offset = (block->Address + extra) & mask;
        const unsigned int kind = block->kind();
        unsigned int remaining = block->size();
        const unsigned int leading = offset - block->Address;
        BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, block);
        StoreBlock* hint;
        if (leading)
        {
            StoreBlock* aligned = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(pStoreBlockAllocator);
            block->Size = leading;
            BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, block);
            remaining -= leading;
            aligned->Address = offset;
            aligned->Size = kind | remaining;
            BSTIntrusiveRBTree_Insert(&pActiveList, aligned, &hint);
            if (aligned->Address > pLastBlock->Address) pLastBlock = aligned;
            block = aligned;
        }
        if (remaining > size)
        {
            StoreBlock* tail = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(pStoreBlockAllocator);
            tail->Address = offset + size;
            remaining -= size;
            tail->Size = kind | remaining;
            BSTIntrusiveRBTree_Insert(&pActiveList, tail, &hint);
            if (tail->Address > pLastBlock->Address) pLastBlock = tail;
            BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, tail);
        }
        block->Size = size | 0x80000000u;
        TotalAllocated += size;
        TotalFree -= size;
    }
    return block;
}
} }
}   // namespace f4m_141d4db40
