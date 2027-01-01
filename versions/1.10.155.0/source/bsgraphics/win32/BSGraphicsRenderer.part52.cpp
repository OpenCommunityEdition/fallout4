#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <dxgiformat.h>

// @f4 0x141d201a0
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,256,0>::Next   bstlocklessqueue.h:289
namespace f4m_141d201b0 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d201b0 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d201b0(LockFreePointerRing141d201b0* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d201b0

// @f4 0x141d20250
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,32,0>::Next   bstlocklessqueue.h:289
namespace f4m_141d20260 {
// Lock-free ring of 32 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d20260 {
    void* slots[32];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d20260(LockFreePointerRing141d20260* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x1f];
    ring->slots[reserved & 0x1f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x1f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d20260

// @f4 0x141d20300
// BSTLocklessQueue::PtrMultiProdCons<ID3D11Query,256,0>::Next   bstlocklessqueue.h:289
namespace f4m_141d20310 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d20310 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d20310(LockFreePointerRing141d20310* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d20310

// @f4 0x141d20470
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:148
namespace f4m_141d20480 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141d20480

// @f4 0x141d204a0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int,4,0>,unsigned int,2,0>::Produce   bstlocklessqueue.h:354
namespace f4m_141d204b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add(&apArg1->m80);
}
}   // namespace f4m_141d204b0

// @f4 0x141d204b0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int,256,0>,unsigned int,128,0>::Produce   bstlocklessqueue.h:354
namespace f4m_141d204c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSTLocklessQueue_PtrMultiProdCons_Add_2(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_2(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_2(&apArg1->m200);
}
}   // namespace f4m_141d204c0

// @f4 0x141d204c0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<unsigned int,32,0>,unsigned int,16,0>::Produce   bstlocklessqueue.h:354
namespace f4m_141d204d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_Add_3(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_3(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_3(&apArg1->m80);
}
}   // namespace f4m_141d204d0

// @f4 0x141d20520
// BSTScatterTableDefaultKVStorage<unsigned __int64,ID3D11InputLayout *>::QKey   bstscattertable.h:1615
namespace f4m_141d20530 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141d20530

// @f4 0x141d20530
// BSTScatterTableEntry<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141d20540 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141d20540

// @f4 0x141d20920
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:916
namespace f4m_141d20930 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141d20930

// @f4 0x141d20d50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1077
namespace f4m_141d20d60 {
struct HashMap_141d20d60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141d20d60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141d20d60* map);

void BSTScatterTableBase_SetAtImpl(HashMap_141d20d60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141d20d60
