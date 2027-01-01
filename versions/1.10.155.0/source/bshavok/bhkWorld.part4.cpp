#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "hkMultiMap.h"
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <Windows.h>
#include <windows.h>
#include "BSNonReentrantSpinLock.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d749f0
// BSCRC32::CRC<hknpBSWorld *>   bscrc32.h:107
namespace f4m_141d74a00 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141d74a00

// @f4 0x141d74a10
// BSCRC32::CRC<hknpBSWorld *>   bscrc32.h:96
namespace f4m_141d74a20 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_141d74a20

// @f4 0x141d74a30
// Find<bhkIWorldStepListener *,ArrayEqualFunctor<bhkIWorldStepListener *,bhkIWorldStepListener *>,BSTArrayHeapAllocator,bhkIWorldStepListener *>   bstarrayalg.h:197
namespace f4m_141d74a40 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141d74a40

// @f4 0x141d74a80
// Find<bhkIWorldStepListener *,BSTArrayHeapAllocator,bhkIWorldStepListener *>   bstarrayalg.h:220
namespace f4m_141d74a90 {
// A qword array with its element count. The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int Find_2(QwordArray* array, uint64_t* value) {
    int found = -1;
    uint32_t i = 0;
    while (i < array->count && found == -1) {
        if (array->data[i] == *value) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}
}   // namespace f4m_141d74a90

// @f4 0x141d74e30
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:962
namespace f4m_141d74e40 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141d74e40

// @f4 0x141d74ef0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:962
namespace f4m_141d74f00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141d74f00

// @f4 0x141d74fb0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:962
namespace f4m_141d74fc0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_3(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141d74fc0

// @f4 0x141d75070
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:527
namespace f4m_141d75080 {
struct ScatterEntry_141d75080 {
    uint64_t key;
    ScatterEntry_141d75080* next;
    ScatterEntry_141d75080(const uint64_t& newKey, ScatterEntry_141d75080* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141d75080;
extern ScatterEntry_141d75080* BSTScatterTableKernel_GetNewEntry(ScatterTable_141d75080* table, ScatterEntry_141d75080* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141d75080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d75080* sentinel;
    int SetAtIfNotPresent(ScatterEntry_141d75080* entries, uint32_t hash, const uint64_t* key);
};

// src: PC_PDB_2019 0x141d75080
int ScatterTable_141d75080::SetAtIfNotPresent(ScatterEntry_141d75080* entries, uint32_t hash, const uint64_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_141d75080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d75080(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141d75080* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d75080* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_141d75080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d75080(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d75080), entry, sizeof(ScatterEntry_141d75080));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d75080(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d75080

// @f4 0x141d751c0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1098
namespace f4m_141d751d0 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_141d751d0
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_2();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_141d751d0::BSTScatterTableBase_SetAtIfNotPresentImpl(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_2();
        result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_141d751d0

// @f4 0x141d76010
// hkAlignedAllocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0> >   hkmemoryrouter.h:304
namespace f4m_141d76020 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedAlloc(void* self, uint32_t offset, uint32_t value);

extern "C" void hkAlignedAllocate_f(uint32_t value, uint32_t index)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* base = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    hkMemoryRouter_alignedAlloc(base, index * 0x8200, value);
}
}   // namespace f4m_141d76020

// @f4 0x141d76050
// hkAlignedDeallocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0> >   hkmemoryrouter.h:312
namespace f4m_141d76060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkAlignedDeallocate_f(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, p);
}
}   // namespace f4m_141d76060

// @f4 0x141d76550
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>   bsautolock.h:104
namespace f4m_141d76560 {
extern void BSReadWriteLock_LockForRead(void* object);

// src: reasoned name; initializes a retained pointer and acquires its non-null object.
void** InitializeRetainedObjectPointer(void** destination, void* object)
{
    *destination = object;
    if (object)
        BSReadWriteLock_LockForRead(object);
    return destination;
}
}   // namespace f4m_141d76560

// @f4 0x141d76580
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d76590 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141d76590

// @f4 0x141d765a0
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d765b0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765b0

// @f4 0x141d765c0
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d765d0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765d0

// @f4 0x141d765e0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::h   bstarray.inl:43
namespace f4m_141d765f0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765f0

// @f4 0x141d76600
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator   bstarray.inl:43
namespace f4m_141d76610 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76610

// @f4 0x141d76620
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayA   bstarray.inl:43
namespace f4m_141d76630 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76630

// @f4 0x141d76640
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArra   bstarray.inl:43
namespace f4m_141d76650 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_7: construct the array allocator and base, then return it.
void* BSTArray_ctor_7(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76650

// @f4 0x141d76660
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayA   bstarray.inl:43
namespace f4m_141d76670 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_8: construct the array allocator and base, then return it.
void* BSTArray_ctor_8(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76670

// @f4 0x141d76680
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::   bstarray.inl:43
namespace f4m_141d76690 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_9: construct the array allocator and base, then return it.
void* BSTArray_ctor_9(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76690

// @f4 0x141d766a0
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocat   bstarray.inl:43
namespace f4m_141d766b0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_10: construct the array allocator and base, then return it.
void* BSTArray_ctor_10(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d766b0

// @f4 0x141d766c0
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d766d0 {
// A heap-allocated BSTArray: allocator block, then the element count.
struct HeapArrayHeader {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// src: reasoned name (constructs the allocator, then the element count, and returns the array)
HeapArrayHeader* HeapArrayHeader_Construct(HeapArrayHeader* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace f4m_141d766d0

// @f4 0x141d766e0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d766f0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_11: construct the array allocator and base, then return it.
void* BSTArray_ctor_11(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d766f0

// @f4 0x141d76700
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d76710 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_12: construct the array allocator and base, then return it.
void* BSTArray_ctor_12(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76710

// @f4 0x141d76b90
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>
namespace f4m_141d76ba0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d76ba0 {
    // Takes a reference.
    hkRefPtr_141d76ba0(const hkRefPtr_141d76ba0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A Havok record: three ints, a vector, a reference-counted object, an int and a pointer.  src: reasoned (layout)
struct HavokReferenceRecord_141d76ba0 {
    HavokReferenceRecord_141d76ba0(const HavokReferenceRecord_141d76ba0& other);

    int32_t a;
    int32_t b;
    int32_t c;
    __m128 vector;
    hkRefPtr_141d76ba0 object;
    int32_t d;
    void* user;
};

// src: reasoned (copy constructor)
HavokReferenceRecord_141d76ba0::HavokReferenceRecord_141d76ba0(const HavokReferenceRecord_141d76ba0& other)
    : a(other.a), b(other.b), c(other.c), vector(other.vector), object(other.object), d(other.d), user(other.user)
{
}
}   // namespace f4m_141d76ba0

// @f4 0x141d76ca0
// DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>::Command<hknpSetBodyPositionCommand>
namespace f4m_141d76cb0 {
struct VectorRecord
{
    uint32_t type;
    uint32_t flags;
    uint32_t index;
    uint32_t count;
    __m128 vector;
    void* payload;

    VectorRecord& DeferredPhysicsWorld_Command_ctor_2(const VectorRecord& source);
};

VectorRecord& VectorRecord::DeferredPhysicsWorld_Command_ctor_2(const VectorRecord& source)
{
    type = source.type;
    flags = source.flags;
    index = source.index;
    count = source.count;
    vector = source.vector;
    payload = source.payload;
    return *this;
}
}   // namespace f4m_141d76cb0

// @f4 0x141d76d90
// DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>::Command<hknpSetBodyVelocityCommand>
namespace f4m_141d76da0 {
struct FUN_141d76da0_Data
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    __m128 unknown010;
    __m128 unknown020;
    uint64_t unknown030;
};

FUN_141d76da0_Data* DeferredPhysicsWorld_Command_ctor_6(FUN_141d76da0_Data* object, const FUN_141d76da0_Data& source)
{
    object->unknown000 = source.unknown000;
    object->unknown004 = source.unknown004;
    object->unknown008 = source.unknown008;
    object->unknown010 = source.unknown010;
    object->unknown020 = source.unknown020;
    object->unknown030 = source.unknown030;
    return object;
}
}   // namespace f4m_141d76da0

// @f4 0x141d76ff0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>   bstlocklessqueue.h:193
namespace f4m_141d77000 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_141d77000

// @f4 0x141d77300
// DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands
namespace f4m_141d77310 {
extern char DAT_143852000[4];

void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct TLCArray_141d77310 {
    TLCArray_141d77310() { BSTAlignedHeapArrayAllocatorBase_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk14;
};

struct DeferredPhysicsWorld {
    struct ThreadLocalCommands {
        ThreadLocalCommands();

        TLCArray_141d77310 a0;
        TLCArray_141d77310 a1;
        TLCArray_141d77310 a2;
        TLCArray_141d77310 a3;
        TLCArray_141d77310 a4;
        uint32_t unk78;
        uint32_t unk7c;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8c;
        char* unk90;
        uint64_t unk98;
        uint64_t unka0;
    };
};

// src: PC_PDB_2019 0x141d77310
DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands()
    : unk84(0), unk88(0), unk8c(0), unk90(DAT_143852000), unka0(0)
{
}
}   // namespace f4m_141d77310

// @f4 0x141d77620
// hclBSWorld::hclBSWorld   bhkworld.h:134
namespace f4m_141d77630 {
struct hkBool
{
    char b;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class hclWorld
{
public:
    struct Options
    {
        hkBool m_onTheFlyNotifications;
    };

    hclWorld(const Options& options) throw();
    virtual ~hclWorld();

    char pad08[0x98];
};

class hclBSWorld : public hclWorld
{
public:
    hclBSWorld(const Options& options) throw();
    virtual ~hclBSWorld();

    BSReadWriteLock WorldLock;      // 0xa0
};

// src: PC_PDB_2019 0x141d77630
hclBSWorld::hclBSWorld(const Options& options) throw()
    : hclWorld(options)
{
}
}   // namespace f4m_141d77630

// @f4 0x141d778f0
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::~BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77900 {
struct BhkCharProxyController;  // bhkCharProxyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharProxyControllerPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d77900

// @f4 0x141d77930
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::~BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77940 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharRigidBodyControllerPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d77940

// @f4 0x141d77970
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::~BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77980 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkIWorldStepListenerPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d77980

// @f4 0x141d779b0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::   bstarray.inl:155
namespace f4m_141d779c0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_4(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace f4m_141d779c0

// @f4 0x141d779e0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocato   bstarray.inl:155
namespace f4m_141d779f0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_5(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d779f0

// @f4 0x141d77a20
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArray   bstarray.inl:155
namespace f4m_141d77a30 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_6(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77a30

// @f4 0x141d77a60
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArr   bstarray.inl:155
namespace f4m_141d77a70 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_7(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77a70

// @f4 0x141d77aa0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArray   bstarray.inl:155
namespace f4m_141d77ab0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_8(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77ab0

// @f4 0x141d77ae0
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>:   bstarray.inl:155
namespace f4m_141d77af0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_9(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77af0

// @f4 0x141d77b20
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator   bstarray.inl:155
namespace f4m_141d77b30 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_10(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77b30

// @f4 0x141d77b60
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<   bstarray.inl:155
namespace f4m_141d77b70 {
void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_11(void* apArg1)
{
    BSTArray_Clear_2(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace f4m_141d77b70

// @f4 0x141d77b90
// BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator   bstarray.inl:155
namespace f4m_141d77ba0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_12(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77ba0

// @f4 0x141d77bd0
// BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::A   bstarray.inl:155
namespace f4m_141d77be0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_13(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77be0

// @f4 0x141d77c10
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_141d77c20 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_14(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77c20

// @f4 0x141d77c50
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>:   bstarray.inl:155
namespace f4m_141d77c60 {
struct ArrayElement60 { uint8_t bytes[0x60]; };
struct ArrayHeader { ArrayElement60* data; uint32_t capacity; uint32_t pad0; uint32_t size; uint32_t pad1; };
void BSTArrayBase_dtor(void* lock);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* lock);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(ArrayElement60* element);
// src: reasoned name
void BSTArray_dtor_15(ArrayHeader* array) {
    if (array->data != 0) {
        if (array->size != 0) {
            size_t count = array->size;
            ArrayElement60* element = array->data;
            do { bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(element); ++element; --count; } while (count != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77c60

// @f4 0x141d77cc0
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAlloca   bstarray.inl:155
namespace f4m_141d77cd0 {
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_dtor(uint64_t);

void BSTArray_dtor_16(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141d77cd0

// @f4 0x141d77d30
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::~BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77d40 {
extern void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_17(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                DeferredPhysicsWorld_ThreadLocalCommands_dtor(data);
                data += 0xa8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_141d77d40

// @f4 0x141d77da0
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_141d77db0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_18(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77db0

// @f4 0x141d77de0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::~BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77df0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_19(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace f4m_141d77df0

// @f4 0x141d77e20
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77e30 {
void BSTArray_Clear_3(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_20(void* apArg1)
{
    BSTArray_Clear_3(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_141d77e30

// @f4 0x141d77fd0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1024
namespace f4m_141d77fe0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141d77fe0

// @f4 0x141d78090
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1024
namespace f4m_141d780a0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141d780a0

// @f4 0x141d78150
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1024
namespace f4m_141d78160 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_141d78160

// @f4 0x141d78360
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::~Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>
namespace f4m_141d78370 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x20.  src: reasoned
struct HavokReferenceOwner_141d78370 {
    void ClearReference();

    uint8_t unk000[0x20];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner_141d78370::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace f4m_141d78370

// @f4 0x141d784c0
// hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141d784d0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141d784d0

// @f4 0x141d785d0
// hkRefPtr<hclBSClothParameterizedWindAction>::~hkRefPtr<hclBSClothParameterizedWindAction>   hkrefptr.inl:61
namespace f4m_141d785e0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141d785e0

// @f4 0x141d78630
// hkRefPtr<hclBSWorld>::~hkRefPtr<hclBSWorld>   hkrefptr.inl:61
namespace f4m_141d78640 {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. Intrusively reference-counted node: a 16-bit count packed next to a
// 16-bit flag word, destroyed through its fourth virtual function when the count reaches zero.
class RefCountedObject {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. Owner of one reference; clearing it drops the object it held.
class RefCountedHandle {
public:
    void hkRefPtr_dtor_2();

    RefCountedObject* m_ptr;
};

void RefCountedHandle::hkRefPtr_dtor_2()
{
    RefCountedObject* old = m_ptr;
    if (old != 0 && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = 0;
}
}   // namespace f4m_141d78640

// @f4 0x141d78690
// hkRefPtr<hknpScaledConvexShape>::~hkRefPtr<hknpScaledConvexShape>   hkrefptr.inl:61
namespace f4m_141d786a0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_3(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141d786a0

// @f4 0x141d78700
// bhkCharProxyManager::DeferredHkObjectInteractionsCmd::~DeferredHkObjectInteractionsCmd
namespace f4m_141d78710 {
class Allocator_141d78710 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141d78710 hkContainerHeapAllocator_s_alloc;

struct RecordBuffer_141d78710 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor(RecordBuffer_141d78710* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Allocator_141d78710* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141d78710

// @f4 0x141d787b0
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds
namespace f4m_141d787c0 {
struct Object;

struct Member48_Object
{
	char data[0x10];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	char pad38[0x8];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
	Member58_Object k58;
};

void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);

void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Object* apThis)
{
	BSTArray_Clear_2(&apThis->k48, 1);
	BSTArrayBase_dtor(&apThis->k58);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->k48);
	if (apThis->u30)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u30);
	apThis->u40 = 0;
	}
	BSTArrayBase_dtor(&apThis->u40);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u30);
	if (apThis->u18)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u18);
	apThis->u28 = 0;
	}
	BSTArrayBase_dtor(&apThis->u28);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u18);
	if (apThis->u0)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(apThis);
	apThis->u10 = 0;
	}
	BSTArrayBase_dtor(&apThis->u10);
	BSTAlignedHeapArrayAllocatorBase_dtor(apThis);
}
}   // namespace f4m_141d787c0

// @f4 0x141d788f0
// DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands
namespace f4m_141d78900 {
// Stand-ins: allocator (Deallocate = BSTAlignedHeapArrayAllocatorBase_Deallocate, dtor = BSTAlignedHeapArrayAllocatorBase_dtor) and size base (dtor = BSTArrayBase_dtor).
class Allocator_FUN_141b11790
{
public:
    ~Allocator_FUN_141b11790() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
};

struct Base_FUN_141b10fc0 : public BSTArrayBase
{
    ~Base_FUN_141b10fc0() throw();
};

template <class T>
class Array_141d78900 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    ~Array_141d78900() throw()
    {
        if (data)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate();
            size = 0;
        }
    }
};

// The array at +0x60 is cleared (BSTArray_Clear) before its own destruction.
template <class T>
class ClearedArray_141d78900 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    void BSTArray_Clear(bool flag) throw();

    ~ClearedArray_141d78900() throw() { BSTArray_Clear(true); }
};

class Member_FUN_141d78160
{
public:
    ~Member_FUN_141d78160() throw();

    char pad[0x40];
};

class Owner_141d78900
{
public:
    ~Owner_141d78900() throw();

    Array_141d78900<void*> a0;                 // 0x00
    Array_141d78900<void*> a1;                 // 0x18
    Array_141d78900<void*> a2;                 // 0x30
    Array_141d78900<void*> a3;                 // 0x48
    ClearedArray_141d78900<void*> a4;          // 0x60
    char pad78[8];
    Member_FUN_141d78160 m;                    // 0x80
};

Owner_141d78900::~Owner_141d78900() throw()
{
}
}   // namespace f4m_141d78900

// @f4 0x141d789f0
// DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::~hknpBSScaleConvexShapeCommand
namespace f4m_141d78a00 {
// The vtable slots this function uses.  src: reasoned name
struct RefThing;

struct RefThingVtable
{
    void* m_pUnused[3];
    void (*m_pDeleteThis)(RefThing* aSelf);
};

// The reference-counted thing the owner holds.  src: reasoned name
struct RefThing
{
    RefThingVtable* m_pVtable;      // +0x00
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// The owner of the reference.  src: reasoned name
struct RefHolder
{
    char pad0[0x20];
    RefThing* m_pField20;  // +0x20
};

// Lowers the low 16-bit count and returns the new whole word.
// src: reasoned name
static __forceinline long DecRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue - 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
    return newValue;
}

// Drops the held reference, deleting the thing when its count reaches zero.
// src: reasoned name
void DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor(RefHolder* self)
{
    RefThing* thing = self->m_pField20;
    if (thing && *(unsigned short*)((char*)thing + 0x0A) != 0)
    {
        long value = DecRef16(&thing->m_uiRefAndFlags);
        if ((value & 0xFFFF) == 0)
            thing->m_pVtable->m_pDeleteThis(thing);
    }
    self->m_pField20 = NULL;
}
}   // namespace f4m_141d78a00

// @f4 0x141d78ce0
// hclSimpleWindAction::operator new   hclsimplewindaction.h:24
namespace f4m_141d78cf0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclSimpleWindAction_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78cf0

// @f4 0x141d78d10
// hclWorld::operator new   hclworld.h:28
namespace f4m_141d78d20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclWorld_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78d20

// @f4 0x141d78d40
// hkBlockStreamAllocator::operator new   hkblockstreamallocator.h:18
namespace f4m_141d78d50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkBlockStreamAllocator_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78d50

// @f4 0x141d78d80
// hkTaskQueue::operator new   hktaskqueue.h:120
namespace f4m_141d78d90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkTaskQueue_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78d90

// @f4 0x141d78db0
// hkbnpPhysicsInterface::operator new   hkbnpphysicsinterface.h:54
namespace f4m_141d78dc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbnpPhysicsInterface_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78dc0

// @f4 0x141d78de0
// hknpBSBroadPhaseConfig::operator new   hknpbsbroadphaseconfig.h:75
namespace f4m_141d78df0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSBroadPhaseConfig_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78df0

// @f4 0x141d78e20
// hknpBSWorld::operator new   bhkworld.h:158
namespace f4m_141d78e30 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSWorld_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78e30

// @f4 0x141d78e70
// hknpPhysicsSystem::operator new   hknpphysicssystem.h:125
namespace f4m_141d78e80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpPhysicsSystem_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78e80

// @f4 0x141d78ea0
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::operator delete   bhkworld.cpp:2992
namespace f4m_141d78eb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DeferredPhysicsWorld_Command_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141d78eb0

// @f4 0x141d791f0
// bhkWorld::operator delete   bhkworld.h:334
namespace f4m_141d79200 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkWorld_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141d79200

// @f4 0x141d79230
// hclWorld::operator delete   hclworld.h:28
namespace f4m_141d79240 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclWorld_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141d79240

// @f4 0x141d79280
// hknpBSShapeCodec::operator delete   hknpbsshapecodec.h:35
namespace f4m_141d79290 {
// Header Havok puts in front of every reference-counted allocation; the allocator remembers the
// block size there.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The per-thread router; only its heap allocator is used here.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: PDB 1.10.155 hknpBSShapeCodec::operator delete
void __fastcall hknpBSShapeCodec_op_delete(hkReferencedObject* p, unsigned __int64 nbytes)
{
    unsigned int size = (unsigned int)nbytes;
    if (p->m_memSizeAndFlags != (unsigned short)0xffff)
        size = p->m_memSizeAndFlags;

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace f4m_141d79290

// @f4 0x141d792d0
// hknpBSWorld::operator delete   bhkworld.h:158
namespace f4m_141d792e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// hknpBSWorld_op_delete: frees a block through the current thread's allocator, using the block's
// recorded size unless it is unknown (0xFFFF), in which case the caller's size is used.

struct ThreadAllocator
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Free(void* a_block, unsigned int a_size);
};

struct ThreadMemoryContext
{
    unsigned char pad00[0x58];
    ThreadAllocator* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct SizedBlock
{
    void hknpBSWorld_op_delete(unsigned long long a_size);

    unsigned char pad00[0xa];
    unsigned short recordedSize;
};

void SizedBlock::hknpBSWorld_op_delete(unsigned long long a_size)
{
    if (recordedSize != 0xffff) {
        a_size = recordedSize;
    }
    ThreadMemoryContext* context = static_cast<ThreadMemoryContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->Free(this, static_cast<unsigned int>(a_size));
}
}   // namespace f4m_141d792e0

// @f4 0x141d79320
// hknpBackfaceCollisionModifier::operator delete   hknpbackfacecollisionmodifier.h:39
namespace f4m_141d79330 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpBackfaceCollisionModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141d79330

// @f4 0x141d79360
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::operator=   bsautolock.h:118
namespace f4m_141d79370 {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct Cls_141d79370 {
    void* ptr;
};

extern "C" Cls_141d79370* BSAutoLock_op_assign(Cls_141d79370* self, void* value)
{
    if (value != self->ptr) {
        BSReadWriteLock_LockForRead(value);
        if (self->ptr != nullptr) {
            BSReadWriteLock_UnlockRead(self->ptr);
        }
        self->ptr = value;
    }
    return self;
}
}   // namespace f4m_141d79370

// @f4 0x141d79760
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_141d79770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor_21(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTArray_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor_21(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d79770

// @f4 0x141d797c0
// BSTScatterTableEntry<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141d797d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object141d797d0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object141d797d0* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object141d797d0* Object141d797d0::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141d797d0

// @f4 0x141d79810
// BSTScatterTableEntry<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141d79820 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141d79820

// @f4 0x141d79860
// BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_141d79870 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141d79870

// @f4 0x141d798b0
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::`scalar deleting destructor'
namespace f4m_141d798c0 {
union PackedReferenceCounts
{
    long value;
    struct
    {
        unsigned int references : 16;
        unsigned int flags : 16;
    } parts;
};

struct PackedReferenceObject
{
    void** vtable;
    PackedReferenceCounts counts;
};

extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// src: reasoned name; releases a packed reference and optionally frees its aligned owner.
void* DestroyPackedReferenceOwner(void* owner, unsigned int flags)
{
    PackedReferenceObject** slot = reinterpret_cast<PackedReferenceObject**>(
        static_cast<char*>(owner) + 0x20);
    PackedReferenceObject* object = *slot;
    if (object && object->counts.parts.flags) {

        PackedReferenceCounts expected;
        PackedReferenceCounts desired;
        do {
            expected.value = object->counts.value;
            desired = expected;
            --desired.parts.references;
        } while (_InterlockedCompareExchange(&object->counts.value,
                    desired.value, expected.value) != expected.value);
        if (!desired.parts.references) {
            typedef void (*Release)(PackedReferenceObject*);
            ((Release)object->vtable[3])(object);
        }
    }
    *slot = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, owner, true);
    }
    return owner;
}
}   // namespace f4m_141d798c0

// @f4 0x141d79c00
// hkRefPtr<hclBSClothParameterizedWindAction>::`scalar deleting destructor'
namespace f4m_141d79c10 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d79c10 {
    hkRefPtr_141d79c10& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141d79c10& hkRefPtr_141d79c10::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_141d79c10

// @f4 0x141d79c70
// bhkCharProxyManager::DeferredHkObjectInteractionsCmd::`scalar deleting destructor'
namespace f4m_141d79c80 {
// Reference: saved FNV hkpcharacterproxy.cpp owned-array teardown; target stride48, global allocator, and independent outer MemoryManager release.
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28;};
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {Entry* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->Free(data,(cap&0x3fffffff)*sizeof(Entry));data=0;capacity=0x80000000;}};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;
struct Object {void* field0;Array entries;Object* bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_destructor(unsigned);};
Object* Object::bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_destructor(unsigned flags){entries.Clear(&hkContainerHeapAllocator_s_alloc);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141d79c80

// @f4 0x141d79e00
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::`scalar deleting destructor'
namespace f4m_141d79e10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d79e10

// @f4 0x141d79e60
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::`scalar deleting destructor'
namespace f4m_141d79e70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d79e70

// @f4 0x141d79ec0
// DeferredPhysicsWorld::ThreadLocalCommands::`scalar deleting destructor'
namespace f4m_141d79ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void*, int);

void* DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DeferredPhysicsWorld_ThreadLocalCommands_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d79ed0

// @f4 0x141d79fe0
// bhkMultithreadedSystem::`scalar deleting destructor'
namespace f4m_141d79ff0 {
// Data and callees, by address.
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void bhkMultithreadedSystem_dtor(void* self);
void MemoryManager_UpdateInitState(void* pool, void* initState);
void MemoryManager_Deallocate(void* pool, void* block, int zero);

// Runs the object's teardown; when bit 0 of flags is set, releases the block through the shared pool.
// Returns the object pointer.
void* bhkMultithreadedSystem_scalar_deleting_destructor(void* self, uint32_t flags) {
    bhkMultithreadedSystem_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141d79ff0

// @f4 0x141d7a0a0
// hclBSWorld::`scalar deleting destructor'
namespace f4m_141d7a0b0 {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d7a0b0

// @f4 0x141d7a100
// hknpBSShapeCodec::`scalar deleting destructor'
namespace f4m_141d7a110 {
// src: PC_PDB_2019 0x141d7a110
// hknpBSShapeCodec is the shape tag codec the Havok world installs: a reference counted
// hknpShapeTagCodec that is also a static singleton. Its deleting destructor releases the
// singleton and, when the delete flag is set, returns the storage to Havok's thread-local
// memory router, using the allocation size recorded in the object header (0xFFFF means the
// object was allocated as a plain block of its own size).

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern void* DAT_1465434b8;          // hknpBSShapeCodec* pinstanceS
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() { }
};

class hknpShapeTagCodec : public hkBaseObject
{
public:
    virtual ~hknpShapeTagCodec() { }

    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a
    unsigned int m_unk0c;         // +0x0c
    unsigned char m_type;         // +0x10
};

template <class T>
class BSTSingletonSDM
{
};

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec>
{
public:
    virtual ~hknpBSShapeCodec()
    {
        DAT_1465434b8 = 0;
    }

    unsigned int m_unk18;   // +0x18, the class occupies 0x20 bytes

    static void operator delete(void* p, unsigned __int64 nbytes)
    {
        unsigned int numBytes = (unsigned int)nbytes;
        unsigned short recorded = ((hknpBSShapeCodec*)p)->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
    }
};

// The codec's storage; destroying it releases the singleton.
hknpBSShapeCodec g_shapeCodec;
}   // namespace f4m_141d7a110

// @f4 0x141d7a220
// hknpBackfaceCollisionModifier::`scalar deleting destructor'
namespace f4m_141d7a230 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142cbe828[];
extern uint64_t DAT_1459d6e00;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBackfaceCollisionModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  DAT_1459d6e00 = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cbe828);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141d7a230

// @f4 0x141d7a270
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141d7a280 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_141d7a280

// @f4 0x141d7a3b0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a3c0 {
class hknpBSWorld;

struct __declspec(align(16)) hknpSetBodyPositionCommand {
    uint32_t m0;
    uint32_t m1;
    uint32_t m2;
    uint32_t m3;
    __m128 m4;
};

namespace DeferredPhysicsWorld {
template <class T>
struct Command {
    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};
}

template <int N>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};

typedef DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> Cmd;
typedef BSTAlignedHeapArrayAllocator<16>::Allocator Alloc;
typedef BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor Functor;

// BSTArray layout: the allocator is the primary base at offset 0; BSTArrayBase is the
// secondary base at offset 16 (the vptr and data pointer occupy the first 16 bytes).
struct MyArray : Alloc, BSTArrayBase {
    uint32_t Add(Cmd&& amValue);
};

// src: PC_PDB_2019 0x141d7a3c0
uint32_t MyArray::Add(Cmd&& amValue)
{
    Functor functor(static_cast<Alloc*>(this));
    uint32_t index = this->BSTArrayBase::AddUninitialized(functor, capacity, sizeof(Cmd));
    Cmd* item = (Cmd*)data + index;
    if (item) {
        memcpy(&item->NPCommand.m0, &amValue.NPCommand.m0, 16);
        item->NPCommand.m4 = amValue.NPCommand.m4;
        item->pPhysicsWorld = amValue.pPhysicsWorld;
    }
    return index;
}
}   // namespace f4m_141d7a3c0

// @f4 0x141d7a4d0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a4e0 {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* data;             // 0x00
        uint32_t capacity;      // 0x08
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

struct hkVector4f
{
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpBSWorld;

struct hknpSetBodyVelocityCommand
{
    hknpSetBodyVelocityCommand(const hknpSetBodyVelocityCommand& o) throw()
        : m_a(o.m_a), m_b(o.m_b), m_c(o.m_c), m_linearVelocity(o.m_linearVelocity), m_angularVelocity(o.m_angularVelocity) {}
    uint32_t m_a;                   // 0x00
    uint32_t m_b;                   // 0x04
    uint32_t m_c;                   // 0x08
    hkVector4f m_linearVelocity;    // 0x10
    hkVector4f m_angularVelocity;   // 0x20
};

namespace DeferredPhysicsWorld
{
    template <class T>
    struct Command
    {
        Command(const Command& o) throw() : NPCommand(o.NPCommand), pPhysicsWorld(o.pPhysicsWorld) {}
        T NPCommand;                // 0x00
        hknpBSWorld* pPhysicsWorld; // 0x30
    };
}

template <class T, class A>
class BSTArray : public A
{
public:
    uint32_t Add(T&& amValue);
    BSTArrayBase base;      // 0x10
};

// src: PC_PDB_2019 0x141d7a4e0
template <class T, class A>
uint32_t BSTArray<T, A>::Add(T&& amValue)
{
    typename BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    T* p = &static_cast<T*>(this->data)[index];
    new (p) T(amValue);
    return index;
}

template class BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>;
}   // namespace f4m_141d7a4e0

// @f4 0x141d7a560
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::Add   bstlocklessqueue.h:218
namespace f4m_141d7a570 {
struct LockFreeQueue_141d7a570 {
    void* items[0x1000];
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
void LockFreeQueue_141d7a570::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace f4m_141d7a570

// @f4 0x141d7a640
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a650 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkIWorldStepListenerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkIWorldStepListener*));
}
}   // namespace f4m_141d7a650

// @f4 0x141d7a680
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a690 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141d7a690

// @f4 0x141d7a700
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a710 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace f4m_141d7a710

// @f4 0x141d7a740
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a750 {
// Heap block of a BSTArray aligned to N bytes.  src: RTTI
template <uint32_t N>
class BSTAlignedHeapArrayAllocator
{
public:
	struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor  // src: RTTI
	{
		AllocatorFunctor(BSTAlignedHeapArrayAllocator* a_allocator) : allocator(a_allocator) {}
		bool Allocate(uint32_t count, uint32_t itemSize);
		bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
		void Deallocate();

		BSTAlignedHeapArrayAllocator* allocator;
	};

	void*    data;      // 00
	uint32_t capacity;  // 08
};

// src: reasoned - BSTArray of 0x60-byte elements (16-byte aligned heap): append one uninitialized element.
struct AlignedElementArray
{
	uint32_t BSTArray_AddUninitialized();

	BSTAlignedHeapArrayAllocator<16> allocator;  // 00
	BSTArrayBase                     base;       // 10
};

uint32_t AlignedElementArray::BSTArray_AddUninitialized()
{
	uint32_t capacity = allocator.capacity;
	BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
	return base.AddUninitialized(functor, capacity, 0x60);
}
}   // namespace f4m_141d7a750

// @f4 0x141d7a780
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a790 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40_141d7a790(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141d7a790

// @f4 0x141d7a800
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_141d7a810 {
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

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141d7a810

// @f4 0x141d7a960
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7a970 {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharProxyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a970

// @f4 0x141d7a990
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7a9a0 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharRigidBodyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a9a0

// @f4 0x141d7a9c0
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7a9d0 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkIWorldStepListenerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a9d0

// @f4 0x141d7a9f0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aa00 {
typedef uint64_t code_t(...);


void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTArray_Clear(int64_t *a1,char a2)
{

  int64_t *pl2;
  int64_t *pl3;
  uint64_t u4;


  
  if (*a1 != 0) {
    if (*(uint32_t *)(a1 + 2) != 0) {
      pl3 = (int64_t *)(*a1 + 0x20);
      u4 = (uint64_t)*(uint32_t *)(a1 + 2);
      do {
        pl2 = (int64_t *)*pl3;
        if ((pl2 != (int64_t *)0x0)) {
          HkRemoveReference((void *)pl2);
        }
        *pl3 = 0;
        pl3 = pl3 + 8;
        u4 = u4 - 1;
      } while (u4 != 0);
    }
    if (a2 != '\0') {
      BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(a1));
    }
    *(uint32_t *)(a1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_141d7aa00

// @f4 0x141d7aaa0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aab0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_4(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aab0

// @f4 0x141d7aad0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aae0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_5(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aae0

// @f4 0x141d7ab00
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ab10 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_6(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab10

// @f4 0x141d7ab30
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ab40 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_7(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab40

// @f4 0x141d7ab60
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ab70 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_8(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab70

// @f4 0x141d7ab90
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aba0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_9(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aba0

// @f4 0x141d7abc0
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7abd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* BSTAlignedHeapArrayAllocatorBase_Deallocate(Object*);

void BSTArray_Clear_2(Object* apArg1, unsigned char apArg2)
{
    Object3* value9 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m14;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                int value5 = ((Object3*)((uint8_t*)cur - 0xc))->mc;
                ((Object3*)((uint8_t*)cur - 0xc))->m8 = 0;
                if (value5 >= 0)
                {
                    ((Object4*)hkContainerHeapAllocator_s_alloc)->vf4(((Object3*)((uint8_t*)cur - 0xc))->m0, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
                }
                ((Object3*)((uint8_t*)cur - 0xc))->m0 = 0;
                ((Object3*)((uint8_t*)cur - 0xc))->mc = 0x80000000;
                cur = (Object3*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value9 = value7;
    }
}
}   // namespace f4m_141d7abd0

// @f4 0x141d7ac70
// BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ac80 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_10(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ac80

// @f4 0x141d7aca0
// BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7acb0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_11(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7acb0

// @f4 0x141d7acd0
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ace0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_12(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ace0

// @f4 0x141d7ad00
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ad10 {
extern "C" void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_13(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141d7ad10

// @f4 0x141d7ad70
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ad80 {
extern "C" void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_14(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141d7ad80

// @f4 0x141d7ade0
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7adf0 {
// DeferredPhysicsWorld::ThreadLocalCommands (168 bytes)
struct DeferredPhysicsWorld_ThreadLocalCommands {
    // DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands  // src: modding community (Buffout 4 PDB)
    void DeferredPhysicsWorld_ThreadLocalCommands_dtor();

    uint8_t bytes[168];
};

// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>
struct DeferredPhysicsWorld_ThreadLocalCommandsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void DeferredPhysicsWorld_ThreadLocalCommandsArray::Clear(bool freeMemory)
{
    if (data) {
        DeferredPhysicsWorld_ThreadLocalCommands* items = static_cast<DeferredPhysicsWorld_ThreadLocalCommands*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].DeferredPhysicsWorld_ThreadLocalCommands_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7adf0

// @f4 0x141d7ae50
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ae60 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_15(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ae60

// @f4 0x141d7ae80
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ae90 {
struct Entry;

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;

    void BSTArray_Clear_16(bool releaseStorage);
};

void BSTArray_DestructItems(EntryArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(Entry** entries);

void EntryArray::BSTArray_Clear_16(bool releaseStorage)
{
    if (entries)
    {
        BSTArray_DestructItems(this, 0, size);
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(&entries);
        size = 0;
    }
}
}   // namespace f4m_141d7ae90

// @f4 0x141d7aec0
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aed0 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray_141d7aed0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_3(RefCountedArray_141d7aed0* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141d7aed0

// @f4 0x141d7af90
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141d7afa0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d7afa0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d7afa0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x1000];  // 0
    Bucket_141d7afa0 buckets[4];    // 8000
};

void Object_141d7afa0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d7afa0

// @f4 0x141d7afe0
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141d7aff0 {
extern char DAT_143852000[];
void BSTAlignedHeapArrayAllocatorBase_ctor(void* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

struct SubArrayAllocator141d7aff0
{
    void* data;
    uint32_t capacity;
};

struct SubArray141d7aff0
{
    SubArray141d7aff0()
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    SubArrayAllocator141d7aff0 allocator;
    BSTArrayBase base;
};

struct Entry141d7aff0
{
    Entry141d7aff0() : count(0), flags(0), reserved(0), owner(DAT_143852000), extra(0) {}
    SubArray141d7aff0 array0;
    SubArray141d7aff0 array1;
    SubArray141d7aff0 array2;
    SubArray141d7aff0 array3;
    SubArray141d7aff0 array4;
    char pad78[0xc];
    uint32_t count;
    uint32_t flags;
    uint32_t reserved;
    void* owner;
    char pad98[8];
    void* extra;
};

struct EntryArray141d7aff0
{
    Entry141d7aff0* data;
};

// Constructs count entries in place, starting at index.
void BSTArray_ConstructDefaultItems(EntryArray141d7aff0* array, uint32_t index, uint32_t count)
{
    Entry141d7aff0* entry = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (entry) Entry141d7aff0;
        ++entry;
    }
}
}   // namespace f4m_141d7aff0

// @f4 0x141d7b0c0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141d7b0d0 {
struct ArraySlot24_141d7b0d0 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray_141d7b0d0 { ArraySlot24_141d7b0d0* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray_141d7b0d0::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24_141d7b0d0* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24_141d7b0d0* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace f4m_141d7b0d0

// @f4 0x141d7b1e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d7b1f0 {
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
}   // namespace f4m_141d7b1f0

// @f4 0x141d7b220
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d7b230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b230

// @f4 0x141d7b260
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d7b270 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b270

// @f4 0x141d7b360
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b370 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_141d7b370 {
    // Drops the reference.
    ~hkRefPtr_141d7b370()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement_141d7b370 {
    uint8_t unk00[0x20];
    hkRefPtr_141d7b370 object;
    uint8_t unk28[0x18];
};

// An hkArray of those elements: only its data pointer is used here.  src: reasoned
struct HavokReferenceElementArray_141d7b370 {
    HavokReferenceElement_141d7b370* data;
};

// src: reasoned name (destroys count elements from start)
void DestructHavokElements_141d7b370(HavokReferenceElementArray_141d7b370* array, unsigned int start, unsigned int count)
{
    HavokReferenceElement_141d7b370* elements = array->data + start;
    for (unsigned int i = 0; i < count; i++)
        elements[i].~HavokReferenceElement_141d7b370();
}
}   // namespace f4m_141d7b370

// @f4 0x141d7b440
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b450 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Item48 { char data[0x30]; };

struct Entry18
{
    uint64_t id;
    Item48* data;
    int size;
    uint32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(data, (capacityAndFlags & 0x3fffffff) * sizeof(Item48));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct Holder_141d7b450
{
    Entry18* entries;
    void BSTArray_DestructItems_2(uint32_t start, uint32_t count);
};

void Holder_141d7b450::BSTArray_DestructItems_2(uint32_t start, uint32_t count)
{
    Entry18* e = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        e[i].ClearAndDeallocate();
}
}   // namespace f4m_141d7b450

// @f4 0x141d7b500
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b510 {
struct Element96_141d7b510 { char bytes[0x60]; };
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Element96_141d7b510* e);
struct Element96Array_141d7b510 { Element96_141d7b510* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array_141d7b510::DestroyRange(uint32_t index, uint32_t count) { Element96_141d7b510* p = data + index; for (uint32_t i = 0; i < count; i++) bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(&p[i]); }
}   // namespace f4m_141d7b510

// @f4 0x141d7b540
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b550 {
// The same machine code as BSTArray<BSPathingNode,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1407a4250); the declarations below are named after that copy's types.

// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems_3(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::BSTArray_DestructItems_3(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();
        ++item;
    }
}
}   // namespace f4m_141d7b550

// @f4 0x141d7b580
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b590 {
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* element);

struct ElementArrayOwner_141d7b590
{
    uint8_t* elements;
};

void BSTArray_DestructItems_4(ElementArrayOwner_141d7b590* owner, uint32_t index, uint32_t count)
{
    uint8_t* element = owner->elements + (uint64_t)index * 0xa8;
    for (uint32_t i = 0; i < count; ++i)
    {
        DeferredPhysicsWorld_ThreadLocalCommands_dtor(element);
        element += 0xa8;
    }
}
}   // namespace f4m_141d7b590

// @f4 0x141d7b5d0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b5e0 {
struct bhkNPCollisionObject;

// src: PDB 1.10.155
template <class T>
struct NiPointer { T* ptr; };

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct bhkNPCollisionObject {
    virtual void unknownVirtual();
    virtual void decRef();
    volatile long refCount;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x141d7b5e0
void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> ItemArray;
    ItemArray* item = reinterpret_cast<ItemArray*>((char*)this->data + (size_t)aiStartIndex * 24);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)item->data;
            if (items != nullptr)
            {
                unsigned int count = item->size;
                if (count != 0)
                {
                    unsigned __int64 n = count;
                    do
                    {
                        bhkNPCollisionObject* object = items->ptr;
                        if (object != nullptr)
                        {
                            uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                            if (newRefCount == 0)
                                object->decRef();
                        }
                        ++items;
                    } while (--n != 0);
                }
                item->Deallocate();
                item->size = 0;
            }
            BSTArrayBase_dtor(static_cast<BSTArrayBase*>(item));
            BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(item));
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141d7b5e0

// @f4 0x141d7b680
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b690 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_141d7b690 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_141d7b690(hkRefPtrArray_141d7b690* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_141d7b690

// @f4 0x141d7b750
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:236
namespace f4m_141d7b760 {
struct hknpBSWorld; // src: PDB 1.10.155

// Scatter-table entry: the stored world pointer plus the link to the next
// entry in its bucket. src: PDB 1.10.155
// (BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>)
struct BSTScatterTableEntry
{
    hknpBSWorld* Item;              // offset 0
    BSTScatterTableEntry* pNext;    // offset 8
};

// Scatter-table kernel: free-list state of the table.
// src: PDB 1.10.155
// (BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,...>,8>)
struct BSTScatterTableKernel
{
    char reserved;                  // offset 0
    unsigned int uiSize;            // offset 4
    unsigned int uiFree;            // offset 8
    unsigned int uiLastFree;        // offset 0xC
    BSTScatterTableEntry* pTerminator; // offset 0x10

    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTableEntry* apTable);
};

// Returns an unused entry from the table's free list, or null when none is
// free. src: PDB 1.10.155 (BSTScatterTableKernel<...>::GetNewEntry)
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry(BSTScatterTableEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSTScatterTableEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            BSTScatterTableEntry* entry = &apTable[uiLastFree];
            if (entry->pNext == nullptr)
                result = entry;
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_141d7b760

// @f4 0x141d7b7a0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_141d7b7b0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100_141d7b7b0(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_141d7b7b0

// @f4 0x141d7b7d0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:171
namespace f4m_141d7b7e0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141d7b7e0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141d7b7e0(const Entry_141d7b7e0* a_it, const Entry_141d7b7e0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141d7b7e0* BSTScatterTableKernel_GetOccupied(Entry_141d7b7e0* a_begin, Entry_141d7b7e0* a_end)
{
    while (IsEmpty_141d7b7e0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141d7b7e0

// @f4 0x141d7b7f0
// bhkWorld::GetRTTI   bhkworld.h:331
namespace f4m_141d7b800 {
class NiRTTI;
class bhkWorld;
extern const NiRTTI bhkWorld_ms_RTTI;

// src: RTTI identifies the receiver of bhkWorld_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkWorld_GetRTTI(const bhkWorld*)
{
    return &bhkWorld_ms_RTTI;
}
}   // namespace f4m_141d7b800

// @f4 0x141d7b810
// bhkWorld::GethkOrigin   bhkworld.h:358
namespace f4m_141d7b820 {
// lea rax, [rcx + 0x50]. // src: reasoned name

void* bhkWorld_GethkOrigin(void* self)
{
    return (char*)self + 0x50;
}
}   // namespace f4m_141d7b820

// @f4 0x141d7b820
// BSTScatterTableDefaultHashPolicy<hknpBSWorld *>::Hash   bstscattertable.h:1634
namespace f4m_141d7b830 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141d7b830

// @f4 0x141d7b870
// BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141d7b880 {
extern unsigned char DAT_146543c70[];
extern void* DAT_1465434b0;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1465434b0 == 0)
    {
        DAT_1465434b0 = bhkBipedOrientationController_ctor(DAT_146543c70);
    }
}
}   // namespace f4m_141d7b880

// @f4 0x141d7b8a0
// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141d7b8b0 {
extern unsigned char DAT_1465434c0[];
extern void* DAT_1458e0ad8;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDM_InitSDM_2()
{
    if (DAT_1458e0ad8 == 0)
    {
        DAT_1458e0ad8 = bhkCollisionFilter_ctor(DAT_1465434c0);
    }
}
}   // namespace f4m_141d7b8b0

// @f4 0x141d7b8d0
// BSTSingletonSDM<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141d7b8e0 {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* bhkMultithreadedSystem_ctor();
};

extern Registry DAT_146543c80;
extern void* DAT_1459db6b0;  // cached entry

void BSTSingletonSDM_InitSDM_3()
{
	if (!DAT_1459db6b0)
		DAT_1459db6b0 = DAT_146543c80.bhkMultithreadedSystem_ctor();
}
}   // namespace f4m_141d7b8e0

// @f4 0x141d7b970
// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController> > >::InitSDM   bstsingleton.h:101
namespace f4m_141d7b980 {
extern unsigned char DAT_146543c70[];
extern void* DAT_1465434b0;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1465434b0 == 0)
    {
        DAT_1465434b0 = bhkBipedOrientationController_ctor(DAT_146543c70);
    }
}
}   // namespace f4m_141d7b980

// @f4 0x141d7b9a0
// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter> > >::InitSDM   bstsingleton.h:101
namespace f4m_141d7b9b0 {
extern unsigned char DAT_1465434c0[];
extern void* DAT_1458e0ad8;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDMBase_InitSDM_2()
{
    if (DAT_1458e0ad8 == 0)
    {
        DAT_1458e0ad8 = bhkCollisionFilter_ctor(DAT_1465434c0);
    }
}
}   // namespace f4m_141d7b9b0

// @f4 0x141d7b9d0
// BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem> > >::InitSDM   bstsingleton.h:101
namespace f4m_141d7b9e0 {
extern void* DAT_1459db6b0;
extern uint8_t DAT_146543c80[];
void* bhkMultithreadedSystem_ctor(void* source);

// src: reasoned name (creates the cached global object on first use)
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_1459db6b0)
        DAT_1459db6b0 = bhkMultithreadedSystem_ctor(DAT_146543c80);
}
}   // namespace f4m_141d7b9e0

// @f4 0x141d7ba90
// BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7baa0 {
// Object held by the global pointer DAT_1465434b0; its first virtual slot releases it.
class ReleasableObject
{
public:
    virtual void Release(bool freeMemory);
};

extern ReleasableObject* DAT_1465434b0;

void BSTSingletonSDM_KillSDM(void)
{
    ReleasableObject* object = DAT_1465434b0;
    if (object != NULL) {
        object->Release(false);
        DAT_1465434b0 = NULL;
    }
}
}   // namespace f4m_141d7baa0

// @f4 0x141d7bac0
// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bad0 {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* g_1458e0ad8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>
struct BhkCollisionFilterSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDM::KillSDM()
{
    if (g_1458e0ad8) {
        g_1458e0ad8->~BhkCollisionFilter();
        g_1458e0ad8 = nullptr;
    }
}
}   // namespace f4m_141d7bad0

// @f4 0x141d7baf0
// BSTSingletonSDM<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bb00 {
extern void* DAT_1459db6b0;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDM_KillSDM_2()
{
    if (DAT_1459db6b0 != 0)
    {
        bhkMultithreadedSystem_dtor(DAT_1459db6b0);
        DAT_1459db6b0 = 0;
    }
}
}   // namespace f4m_141d7bb00

// @f4 0x141d7bb20
// BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bb30 {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* g_1465434b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>
struct HknpBSShapeCodecSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDM::KillSDM()
{
    if (g_1465434b8) {
        g_1465434b8->~HknpBSShapeCodec();
        g_1465434b8 = nullptr;
    }
}
}   // namespace f4m_141d7bb30

// @f4 0x141d7bb50
// BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bb60 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* g_1459d6e00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>
struct HknpBackfaceCollisionModifierSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDM::KillSDM()
{
    if (g_1459d6e00) {
        g_1459d6e00->~HknpBackfaceCollisionModifier();
        g_1459d6e00 = nullptr;
    }
}
}   // namespace f4m_141d7bb60

// @f4 0x141d7bb80
// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bb90 {
// bhkBipedOrientationController: the singleton object (destroyed through its virtual destructor).
class BhkBipedOrientationController {
public:
    virtual ~BhkBipedOrientationController();
};

extern BhkBipedOrientationController* g_1465434b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>
struct BhkBipedOrientationControllerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkBipedOrientationControllerSDMBase::KillSDM()
{
    if (g_1465434b0) {
        g_1465434b0->~BhkBipedOrientationController();
        g_1465434b0 = nullptr;
    }
}
}   // namespace f4m_141d7bb90

// @f4 0x141d7bbb0
// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bbc0 {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* g_1458e0ad8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>
struct BhkCollisionFilterSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDMBase::KillSDM()
{
    if (g_1458e0ad8) {
        g_1458e0ad8->~BhkCollisionFilter();
        g_1458e0ad8 = nullptr;
    }
}
}   // namespace f4m_141d7bbc0

// @f4 0x141d7bbe0
// BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bbf0 {
extern void* DAT_1459db6b0;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_1459db6b0 != 0)
    {
        bhkMultithreadedSystem_dtor(DAT_1459db6b0);
        DAT_1459db6b0 = 0;
    }
}
}   // namespace f4m_141d7bbf0

// @f4 0x141d7bc10
// BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bc20 {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* g_1465434b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>
struct HknpBSShapeCodecSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDMBase::KillSDM()
{
    if (g_1465434b8) {
        g_1465434b8->~HknpBSShapeCodec();
        g_1465434b8 = nullptr;
    }
}
}   // namespace f4m_141d7bc20

// @f4 0x141d7bc40
// BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bc50 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* g_1459d6e00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>
struct HknpBackfaceCollisionModifierSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDMBase::KillSDM()
{
    if (g_1459d6e00) {
        g_1459d6e00->~HknpBackfaceCollisionModifier();
        g_1459d6e00 = nullptr;
    }
}
}   // namespace f4m_141d7bc50

// @f4 0x141d7bc70
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141d7bc80 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BhkIWorldStepListenerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BhkIWorldStepListener*));
}
}   // namespace f4m_141d7bc80

// @f4 0x141d7bca0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::Next   bstlocklessqueue.h:289
namespace f4m_141d7bcb0 {
struct LockFreeQueue_141d7bcb0 {
    void* items[0x1000];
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
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_141d7bcb0::BSTLocklessQueue_PtrMultiProdCons_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_141d7bcb0

// @f4 0x141d7bd60
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:148
namespace f4m_141d7bd70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141d7bd70

// @f4 0x141d7bd70
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:148
namespace f4m_141d7bd80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_141d7bd80

// @f4 0x141d7bd80
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:148
namespace f4m_141d7bd90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_141d7bd90

// @f4 0x141d7c310
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141d7c320 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141d7c320

// @f4 0x141d7c370
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:370
namespace f4m_141d7c380 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141d7c380

// @f4 0x141d7c510
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1120
namespace f4m_141d7c520 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_2(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_141d7c520
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_141d7c520* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_141d7c520
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_141d7c520* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_141d7c520* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry_141d7c520* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_2();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_141d7c520::BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_2();
	return result == 1;
}
}   // namespace f4m_141d7c520

// @f4 0x141d7c700
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141d7c710 {
struct Array {
    void* data; unsigned int capacity; char pad[4]; unsigned int size;
    bool BSTArrayHeapAllocator_Allocate(unsigned int count, unsigned int itemSize);
    bool BSTArrayHeapAllocator_Reallocate(unsigned int count, unsigned int oldSize, unsigned int a, unsigned int b, unsigned int itemSize);
    void BSTArray_ConstructDefaultItems_2(unsigned int start, unsigned int count);
    void BSTArray_DestructItems(unsigned int start, unsigned int count);
    bool BSTArray_SetSize_2(unsigned int newSize);
};
bool Array::BSTArray_SetSize_2(unsigned int newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            BSTArray_DestructItems(newSize, size);
            size = newSize;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) ok = BSTArrayHeapAllocator_Allocate(newSize, 0x18);
        else ok = BSTArrayHeapAllocator_Reallocate(newSize, size, 0, 0, 0x18);
        if (!ok) goto done;
        BSTArray_ConstructDefaultItems_2(size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems(newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_2(size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace f4m_141d7c710

// @f4 0x141d7c9b0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::TryAdd   bstlocklessqueue.h:254
namespace f4m_141d7c9c0 {
// src: PC_PDB_2019 0x141d7c9c0
namespace hkBlockStreamBase { struct Block { char data[0x1000]; }; }

namespace BSTLocklessQueue {

template <class T, unsigned int N, unsigned int F> class PtrMultiProdCons
{
public:
    T* m_apData[N];                    // +0x0000
    char pad8000[0x80];
    volatile long m_uiHead;            // +0x8000 + 0x80
    char pad04[0x7c];
    volatile long m_uiCommit;          // +0x8100
    char pad84[0x7c];
    volatile long m_uiTail;            // +0x8180
    char pad184[0x7c];
    bool TryAdd(T* apElement);
};

template <>
bool PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::TryAdd(hkBlockStreamBase::Block* apElement)
{
    unsigned int uiTail = m_uiTail;
    unsigned int uiNext = uiTail + 1;
    while (((m_uiHead ^ uiNext) & 0xfff) != 0)
    {
        if ((unsigned int)_InterlockedCompareExchange(&m_uiTail, uiNext, uiTail) == uiTail)
        {
            m_apData[uiTail & 0xfff] = apElement;
            unsigned int uiCommit = m_uiCommit;
            while (m_apData[uiCommit & 0xfff])
            {
                if (m_uiCommit == m_uiTail)
                    break;
                if ((unsigned int)_InterlockedCompareExchange(&m_uiCommit, uiCommit + 1, uiCommit) != uiCommit)
                    break;
                uiCommit = m_uiCommit;
            }
            return true;
        }
        uiTail = m_uiTail;
        uiNext = uiTail + 1;
    }
    return false;
}

}
}   // namespace f4m_141d7c9c0

// @f4 0x141d7ca80
// hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141d7ca90 {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141d7ca90

// @f4 0x141d7d260
// hkTaskGraph::clear   hktaskgraph.inl:48
namespace f4m_141d7d270 {
class hkTask;

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkTask : public hkReferencedObject
{
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
};

// src: Havok (hkArrayUtil)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)   // HK_FORCE_INLINE in Havok
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray<T, Allocator>, reduced to what clear() needs)
template <class T, class Allocator>
class hkArray
{
public:
    __forceinline void clear()   // HK_FORCE_INLINE in Havok
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkTaskGraph)
class hkTaskGraph
{
public:
    // src: Havok (hkTaskGraph::TaskInfo)
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;   // 00
        void* m_userData;          // 08
    };

    // src: Havok (hkTaskGraph::Dependency)
    struct Dependency
    {
        unsigned short m_parentId;
        unsigned short m_childId;
    };

    void clear();

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;                // 00
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;       // 10
};

// src: PC_PDB_2019 0x141d7d270
void hkTaskGraph::clear()
{
    m_tasks.clear();
    m_dependencies.clear();
}
}   // namespace f4m_141d7d270

// @f4 0x141d7d300
// hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141d7d310 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141d7d310

// @f4 0x141d7d840
// hkArrayBase<hclFullClothJob>::getCapacity   hkarray.inl:47
namespace f4m_141d7d850 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141d7d850

// @f4 0x141d7d850
// hclClothData::getClothState   hclclothdata.inl:87
namespace f4m_141d7d860 {
// Reasoned: pointer i of the array at 0x58.
struct FUN_141d7d860_Object
{
    void* hclClothData_getClothState(int32_t index) const;

    uint8_t unk00[0x58];
    void**  items; // 0x58
};

void* FUN_141d7d860_Object::hclClothData_getClothState(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_141d7d860

// @f4 0x141d7d860
// hclClothInstance::getCurrentState   hclclothinstance.inl:10
namespace f4m_141d7d870 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int hclClothInstance_getCurrentState(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_141d7d870

// @f4 0x141d7dbe0
// bhkTrapListener::onBodyAddedSignal   bhkworld.h:872
namespace f4m_141d7dbf0 {
// An interface with a function in its fifth virtual slot.
struct Interface_141d7dbf0
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle_141d7dbf0
{
	void* m_object;  // 00

	~Handle_141d7dbf0() {}
};

// Calls the object's fifth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyAddedSignal(Interface_141d7dbf0* a_object, Handle_141d7dbf0 a_handle)
{
	a_object->Unk20();
}
}   // namespace f4m_141d7dbf0

// @f4 0x141d7dbf0
// bhkTrapListener::onBodyRemovedSignal   bhkworld.h:871
namespace f4m_141d7dc00 {
// An interface with a function in its fifth virtual slot.
struct Interface_141d7dbf0
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle_141d7dbf0
{
	void* m_object;  // 00

	~Handle_141d7dbf0() {}
};

// Calls the object's fourth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyRemovedSignal(Interface_141d7dbf0* a_object, Handle_141d7dbf0 a_handle)
{
	a_object->Unk18();
}
}   // namespace f4m_141d7dc00

// @f4 0x141d7df80
// hkRefPtr<hclBSWorld>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7df90 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7df90

// @f4 0x141d7dff0
// hkRefPtr<hkTaskQueue>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e000 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e000

// @f4 0x141d7e060
// hkRefPtr<hkbnpPhysicsInterface>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e070 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_3(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e070

// @f4 0x141d7e0d0
// hkRefPtr<hknpBSWorld>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e0e0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_4(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e0e0

// @f4 0x141d7e140
// hkRefPtr<hknpBroadPhaseConfig>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e150 {
struct FUN_141d7e150_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

struct FUN_141d7e150_Pointer {
    FUN_141d7e150_Object* object;
};

// Assigns a new object to the pointer: atomically drops the low 16-bit count of the previous one, destroying it at zero.
void hkRefPtr_setAndDontIncrementRefCount_5(FUN_141d7e150_Pointer* pointer, FUN_141d7e150_Object* object)
{
    FUN_141d7e150_Object* previous = pointer->object;
    if (previous && previous != object && *((uint16_t*)&previous->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = previous->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&previous->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            previous->Destroy();
        }
    }
    pointer->object = object;
}
}   // namespace f4m_141d7e150
