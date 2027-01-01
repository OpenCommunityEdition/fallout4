#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d1e060
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_141d1e070 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(void**)result = *(void**)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x30);
    value--;
    return value;
}
}   // namespace f4m_141d1e070

// @f4 0x141d1e090
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,4,0>::Add   bstlocklessqueue.h:218
namespace f4m_141d1e0a0 {
struct LockFreeQueue_141d1e0a0 {
    void* items[0x4];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    uint64_t gap0_08;
    uint64_t gap0_09;
    uint64_t gap0_10;
    uint64_t gap0_11;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d1e0a0::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3] = item;
    long tail = writeTail;
    if (items[tail & 0x3]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3]);
    }
}
}   // namespace f4m_141d1e0a0

// @f4 0x141d1e150
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,256,0>::Add   bstlocklessqueue.h:218
namespace f4m_141d1e160 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_141d1e160

// @f4 0x141d1e200
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,32,0>::Add   bstlocklessqueue.h:218
namespace f4m_141d1e210 {
struct LockFreeQueue_141d1e210 {
    void* items[0x20];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d1e210::BSTLocklessQueue_PtrMultiProdCons_Add_2(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1f] = item;
    long tail = writeTail;
    if (items[tail & 0x1f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1f]);
    }
}
}   // namespace f4m_141d1e210

// @f4 0x141d1e2c0
// BSTLocklessQueue::PtrMultiProdCons<ID3D11Query,256,0>::Add   bstlocklessqueue.h:218
namespace f4m_141d1e2d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_141d1e2d0(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_141d1e2d0

// @f4 0x141d1e370
// BSTLocklessQueue::PtrMultiProdCons<BSGraphics::OcclusionQuery,512,0>::Add   bstlocklessqueue.h:218
namespace f4m_141d1e380 {
struct LockFreeQueue_141d1e380 {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d1e380::BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1ff] = item;
    long tail = writeTail;
    if (items[tail & 0x1ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1ff]);
    }
}
}   // namespace f4m_141d1e380

// @f4 0x141d1e440
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int,4,0>,unsigned int,2,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_141d1e450 {
struct Object;

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[0x280];
    uint8_t unknown300[0x8];
};

void BSTLocklessQueue_PtrMultiProdCons_Add(uint8_t*, uint32_t*);
uint32_t* BSTLocklessQueue_PtrMultiProdCons_Next(uint8_t*);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce(Object* object, uint32_t* entry)
{
    uint32_t* node;

    node = BSTLocklessQueue_PtrMultiProdCons_Next(object->unknown300);
    if (node == NULL)
    {
        return false;
    }
    *node = *entry;
    BSTLocklessQueue_PtrMultiProdCons_Add(object->unknown080, node);
    return true;
}
}   // namespace f4m_141d1e450

// @f4 0x141d1e490
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int,256,0>,unsigned int,128,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_141d1e4a0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_2(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_4(void* ring, void* ptr);

struct Cls_141d1e4a0 {
    uint8_t unk00[0x200];
    uint8_t ring[0xa00];
    uint8_t unkC00[0x400];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_2(Cls_141d1e4a0* self, uint32_t* value)
{
    void* slot = BSTLocklessQueue_PtrMultiProdCons_Next_2(&self->unkC00[0]);
    if (slot == nullptr) {
        return false;
    }
    *static_cast<uint32_t*>(slot) = *value;
    BSTLocklessQueue_PtrMultiProdCons_Add_4(&self->ring[0], slot);
    return true;
}
}   // namespace f4m_141d1e4a0

// @f4 0x141d1e4e0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int,32,0>,unsigned int,16,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_141d1e4f0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_3(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* self, void* value);

struct Cls_141d1e4f0 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x300];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_3(Cls_141d1e4f0* self, uint32_t* value)
{
    void* base = self;
    void* result = BSTLocklessQueue_PtrMultiProdCons_Next_3(static_cast<uint8_t*>(base) + 0x380);
    if (result == nullptr) {
        return false;
    }
    *static_cast<uint32_t*>(result) = *value;
    BSTLocklessQueue_PtrMultiProdCons_Add_2(static_cast<uint8_t*>(base) + 0x80, result);
    return true;
}
}   // namespace f4m_141d1e4f0

// @f4 0x141d1e560
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141d1e570 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141d1e570

// @f4 0x141d1e5b0
// BSSmallBlockAllocatorUtil::TLockingUserPool<32,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141d1e5c0 {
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

// src: PC_PDB_2019 0x141d1e5c0
template <>
void* TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e5c0

// @f4 0x141d1e660
// BSSmallBlockAllocatorUtil::TLockingUserPool<40,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141d1e670 {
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

// src: PC_PDB_2019 0x141d1e670
template <>
void* TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e670

// @f4 0x141d1e710
// BSSmallBlockAllocatorUtil::TLockingUserPool<48,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141d1e720 {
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

// src: PC_PDB_2019 0x141d1e720
template <>
void* TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e720

// @f4 0x141d1e7c0
// BSSmallBlockAllocatorUtil::TLockingUserPool<56,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141d1e7d0 {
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

// src: PC_PDB_2019 0x141d1e7d0
template <>
void* TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e7d0

// @f4 0x141d1e870
// BSSmallBlockAllocatorUtil::TLockingUserPool<64,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141d1e880 {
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

// src: PC_PDB_2019 0x141d1e880
template <>
void* TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e880

// @f4 0x141d1e920
// BSGraphics::ResourceCacheAllocator::Allocate   bsgraphicsresourcecache.h:36
namespace f4m_141d1e930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSGraphics_ResourceCacheAllocator_Allocate(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141d1e930

// @f4 0x141d1e9b0
// BSGraphics::Renderer::AlphaBlendStateSetMode   bsgraphicsrenderer.inl:315
namespace f4m_141d1e9c0 {
// Sub-block of the per-thread state: a flags word at its start and a cached value 0xc8 bytes further in.
struct DirtyCachedBlock {
    uint32_t flags;
    char pad[0xc4];
    int cachedValue;
};

// Owner of the sub-block, which sits at offset 0x1b70.
struct StateHolder {
    char pad[0x1b70];
    DirtyCachedBlock block;
};

// Thread-local state pointer and the process-wide fallback used when the thread has none.
extern __declspec(thread) StateHolder* BSGraphics_pCurContext;
extern StateHolder* BSGraphics_pDefaultContext;

// Stores value in the cached slot and sets the dirty bit when the value changes.
void BSGraphics_Renderer_AlphaBlendStateSetMode(void* unused, int value) {
    DirtyCachedBlock* block;
    if (BSGraphics_pCurContext != nullptr) {
        block = &BSGraphics_pCurContext->block;
    } else {
        block = &BSGraphics_pDefaultContext->block;
    }
    if (block->cachedValue != value) {
        block->flags |= 0x10;
        block->cachedValue = value;
    }
}
}   // namespace f4m_141d1e9c0

// @f4 0x141d1ea00
// BSGraphics::Renderer::ApplyConstantGroupVS   bsgraphicsrenderer.inl:1719
namespace f4m_141d1ea10 {
namespace BSGraphics {
enum ConstantGroupLevel { Technique, Material, Geometry, CachedGroupCount };

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

struct RendererShadowState {
    char precedingState[0x620];
    ID3D11Buffer* vertexConstantBuffers[CachedGroupCount];
};

struct RendererData {
    char precedingData[0x1b70];
    RendererShadowState shadowState;
};

extern __declspec(thread) RendererData* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern RendererData* BSGraphics_pDefaultContext;

class Renderer {
public:
    void ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

// src: PC_PDB_2019 0x141d1ea10
void Renderer::ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    // Q14: Select the shadow-state reference rather than the enclosing data pointer.
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    if (aeLevel >= CachedGroupCount || apConstantGroup->pBuffer != state.vertexConstantBuffers[aeLevel]) {
        BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CachedGroupCount)
            state.vertexConstantBuffers[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace f4m_141d1ea10

// @f4 0x141d1ea90
// BSCreateWindow   bscoreutils_win32.inl:619
namespace f4m_141d1eaa0 {
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(
    uint32_t dwExStyle,
    const char* lpClassName,
    const char* lpWindowName,
    uint32_t dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    void* hWndParent,
    void* hMenu,
    void* hInstance,
    void* lpParam);

extern "C" void* BSCreateWindow_f(
    const char* lpClassName,
    const char* lpWindowName,
    uint32_t dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    void* hWndParent,
    void* hMenu,
    void* hInstance,
    void* lpParam)
{
    return CreateWindowExA(0, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
                           hWndParent, hMenu, hInstance, lpParam);
}
}   // namespace f4m_141d1eaa0

// @f4 0x141d1eb30
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_141d1eb40 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141d1eb40

// @f4 0x141d1eba0
// BSGraphics::CheckCurrentThread   bsgraphicsrenderer.cpp:348
namespace f4m_141d1ebb0 {
// Does nothing (an empty override or callback).
void BSGraphics_CheckCurrentThread()
{
}
}   // namespace f4m_141d1ebb0

// @f4 0x141d1ebb0
// BSGraphics::RendererShadowState::Clean   bsgraphicsrenderer_win32.h:906
namespace f4m_141d1ebc0 {
// src: reasoned; keeps only bit 5 of the flags when the argument is true, else clears them. Name unknown.
void BSGraphics_RendererShadowState_Clean(unsigned int* flags, bool keep)
{
    if (keep) {
        *flags &= 0x20;
        return;
    }
    *flags = 0;
}
}   // namespace f4m_141d1ebc0

// @f4 0x141d1ebc0
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_141d1ebd0 {
struct QueuePage_141d1ebd0 {
    uint64_t items[128];
    QueuePage_141d1ebd0* next;
};

struct PagedQueue_141d1ebd0 {
    QueuePage_141d1ebd0* headPage;
    QueuePage_141d1ebd0** tailNextPtr;
    QueuePage_141d1ebd0* tailPage;
    QueuePage_141d1ebd0* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141d1ebd0* queue, QueuePage_141d1ebd0* page);

inline void PagedQueue_141d1ebd0::ReleaseHeadPage(bool freeMem) {
    QueuePage_141d1ebd0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_141d1ebd0(PagedQueue_141d1ebd0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_141d1ebd0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_141d1ebd0

// @f4 0x141d1ed20
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,256,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141d1ed30 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_141d1ed30 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1ed30 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t         table[0x100];  // 000
    Bucket_141d1ed30 buckets[4];    // 800
};

void Object_141d1ed30::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1ed30

// @f4 0x141d1ed60
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,32,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141d1ed70 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_2: clears the object's 0x100-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d1ed70 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1ed70 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_2();

    uint64_t       table[0x20];  // 0
    Bucket_141d1ed70 buckets[4];    // 100
};

void Object_141d1ed70::BSTLocklessQueue_PtrMultiProdCons_Clear_2()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1ed70

// @f4 0x141d1eda0
// BSTLocklessQueue::PtrMultiProdCons<ID3D11Query,256,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141d1edb0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_3: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_141d1edb0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1edb0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_3();

    uint64_t         table[0x100];  // 000
    Bucket_141d1edb0 buckets[4];    // 800
};

void Object_141d1edb0::BSTLocklessQueue_PtrMultiProdCons_Clear_3()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1edb0

// @f4 0x141d1ede0
// BSTLocklessQueue::PtrMultiProdCons<BSGraphics::OcclusionQuery,512,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141d1edf0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_4: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d1edf0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1edf0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_4();

    uint64_t       table[0x200];  // 0
    Bucket_141d1edf0 buckets[4];    // 1000
};

void Object_141d1edf0::BSTLocklessQueue_PtrMultiProdCons_Clear_4()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1edf0

// @f4 0x141d1ee20
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_141d1ee30 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_141d1ee30 {
    uint64_t items[128];
    Page_141d1ee30* next;
};

struct ChunkQueue_141d1ee30 {
    Page_141d1ee30* head;
    Page_141d1ee30** tailNext;
    Page_141d1ee30* tail;
    Page_141d1ee30* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141d1ee30(ChunkQueue_141d1ee30* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_141d1ee30* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_141d1ee30* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_141d1ee30* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_141d1ee30

// @f4 0x141d1ef10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d1ef20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d1ef20

// @f4 0x141d1ef50
// BSSmallBlockAllocatorUtil::TLockingUserPool<32,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Deallocate   bssmallblockallocator.h:419
namespace f4m_141d1ef60 {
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

// src: PC_PDB_2019 0x141d1ef60
template <>
void TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1ef60
