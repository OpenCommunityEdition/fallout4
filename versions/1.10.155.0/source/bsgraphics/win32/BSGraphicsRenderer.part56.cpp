#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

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
