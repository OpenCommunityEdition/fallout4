#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x141d1c010
// <lambda_f8e04f7e0e19d704865fb91e28e9f2d5>::<lambda_f8e04f7e0e19d704865fb91e28e9f2d5>   bsqueuedresourcecollection.h:216
namespace f4m_141d1c020 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_f8e04f7e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141d1c020

// @f4 0x141d1c020
// <lambda_f8e04f7e0e19d704865fb91e28e9f2d5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141d1c030 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_f8e04f7e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141d1c030

// @f4 0x141d1c0b0
// <lambda_8c269c9c6e04fb816722cd566f24e526>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141d1c0c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d0800;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c269c9c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d0800);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d1c0c0

// @f4 0x141d1c100
// <lambda_8c269c9c6e04fb816722cd566f24e526>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141d1c110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d0800;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c269c9c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d0800);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d1c110

// @f4 0x141d1c160
// `anonymous namespace'::AcquireTarget<2>   bsgraphicsrenderer.cpp:168
namespace f4m_141d1c170 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_Add(uint64_t, uint64_t);

uint32_t AcquireTarget_f(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_Next(arg2 + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_Add(arg2 + 0x300, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace f4m_141d1c170

// @f4 0x141d1c1c0
// `anonymous namespace'::AcquireTarget<16>   bsgraphicsrenderer.cpp:168
namespace f4m_141d1c1d0 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_2(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_Add_2(uint64_t, uint64_t);

uint32_t AcquireTarget_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_Next_2(arg2 + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_Add_2(arg2 + 0x380, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace f4m_141d1c1d0

// @f4 0x141d1c220
// `anonymous namespace'::AcquireTarget<128>   bsgraphicsrenderer.cpp:168
namespace f4m_141d1c230 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_3(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_Add_3(uint64_t, uint64_t);

uint32_t AcquireTarget_3(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_Next_3(arg2 + 0x200);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_Add_3(arg2 + 0xc00, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace f4m_141d1c230

// @f4 0x141d1c2c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:342
namespace f4m_141d1c2d0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141d1c2d0

// @f4 0x141d1c330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:962
namespace f4m_141d1c340 {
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
}   // namespace f4m_141d1c340

// @f4 0x141d1c3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:962
namespace f4m_141d1c400 {
struct OwnedObject;

// An object released through its own virtual slot.
struct Releasable_141d1c400
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

// One chained hash-table slot.
struct Slot_141d1c400
{
    void* key;                 // 00
    Releasable_141d1c400* value;  // 08
    Slot_141d1c400* next;      // 10
};

// The table: bucket array at 0x20.
struct Table_141d1c400
{
    int unk00;
    uint32_t count;      // 04
    uint32_t limit;      // 08
    uint32_t unk0C;      // 0C
    void* end;           // 10
    int unk18;
    Slot_141d1c400* buckets;  // 20
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

// Releases every used slot's value and optionally frees the bucket array.
void BSTScatterTableBase_KillTable_2(Table_141d1c400* table, int unused, bool freeBuckets)
{
    Slot_141d1c400* slot = table->buckets;
    if (slot != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next != 0)
            {
                slot->value->unk10();
                slot->next = 0;
            }
            ++slot;
        }
        if (freeBuckets)
        {
            slot = table->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)slot, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_141d1c400

// @f4 0x141d1c4b0
// `anonymous namespace'::ReleaseTarget<2>   bsgraphicsrenderer.cpp:190
namespace f4m_141d1c4c0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* ptr);

extern "C" void ReleaseTarget_f(uint32_t value, void* obj)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(obj);
    void* result = BSTLocklessQueue_PtrMultiProdCons_Next(base + 0x300);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = value;
        BSTLocklessQueue_PtrMultiProdCons_Add(base + 0x80, result);
    }
}
}   // namespace f4m_141d1c4c0

// @f4 0x141d1c4f0
// `anonymous namespace'::ReleaseTarget<16>   bsgraphicsrenderer.cpp:190
namespace f4m_141d1c500 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_2(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* self, void* ptr);

extern "C" void ReleaseTarget_2(int id, void* obj)
{
    void* result = BSTLocklessQueue_PtrMultiProdCons_Next_2(reinterpret_cast<uint8_t*>(obj) + 0x380);
    if (result != nullptr) {
        *reinterpret_cast<int*>(result) = id;
        BSTLocklessQueue_PtrMultiProdCons_Add_2(reinterpret_cast<uint8_t*>(obj) + 0x80, result);
    }
}
}   // namespace f4m_141d1c500

// @f4 0x141d1c530
// `anonymous namespace'::ReleaseTarget<128>   bsgraphicsrenderer.cpp:190
namespace f4m_141d1c540 {
struct LockFreePointerRing;
void PushPointer(LockFreePointerRing* ring, void* pointer);

struct QueueNode {
    uint32_t value;
};

struct NodePool;
QueueNode* BSTLocklessQueue_PtrMultiProdCons_Next_3(NodePool* pool);

struct ValueQueue;

// Takes a node from the queue's pool, stores value in it and pushes it onto the ring.
void ReleaseTarget_3(uint32_t value, ValueQueue* queue) {
    QueueNode* node = BSTLocklessQueue_PtrMultiProdCons_Next_3(reinterpret_cast<NodePool*>(reinterpret_cast<char*>(queue) + 0xC00));
    if (node) {
        node->value = value;
        PushPointer(reinterpret_cast<LockFreePointerRing*>(reinterpret_cast<char*>(queue) + 0x200), node);
    }
}
}   // namespace f4m_141d1c540

// @f4 0x141d1c570
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:438
namespace f4m_141d1c580 {
struct ScatterEntry_141d1c580 {
    uint64_t key;
    uint64_t value;
    ScatterEntry_141d1c580* next;

    ScatterEntry_141d1c580(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry_141d1c580* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141d1c580;
extern ScatterEntry_141d1c580* BSTScatterTableKernel_GetNewEntry(ScatterTable_141d1c580* table, ScatterEntry_141d1c580* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141d1c580 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d1c580* sentinel;

    bool SetAt(ScatterEntry_141d1c580* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x141d1c580
bool ScatterTable_141d1c580::SetAt(ScatterEntry_141d1c580* entries, uint32_t hash, const uint64_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141d1c580* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d1c580(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141d1c580* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141d1c580* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141d1c580* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d1c580(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d1c580), entry, sizeof(ScatterEntry_141d1c580));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d1c580(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d1c580

// @f4 0x141d1c6e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,ID3D11InputLayout *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1058
namespace f4m_141d1c6f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141d1c6f0

// @f4 0x141d1c960
// BSTLocklessQueue::ObjMultiProdCons<unsigned int,2,0>::ObjMultiProdCons<unsigned int,2,0>
namespace f4m_141d1c970 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141d1c970

// @f4 0x141d1c980
// BSTLocklessQueue::ObjMultiProdCons<unsigned int,16,0>::ObjMultiProdCons<unsigned int,16,0>
namespace f4m_141d1c990 {
void BSTLocklessQueue_ObjQueueBase_ctor_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_141d1c990

// @f4 0x141d1c9a0
// BSTLocklessQueue::ObjMultiProdCons<unsigned int,128,0>::ObjMultiProdCons<unsigned int,128,0>
namespace f4m_141d1c9b0 {
void BSTLocklessQueue_ObjQueueBase_ctor_3(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_3(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_141d1c9b0

// @f4 0x141d1cf70
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,256,0>::PtrMultiProdCons<unsigned int,256,0>   bstlocklessqueue.h:193
namespace f4m_141d1cf80 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_141d1cf80

// @f4 0x141d1cfb0
// BSTLocklessQueue::PtrMultiProdCons<unsigned int,32,0>::PtrMultiProdCons<unsigned int,32,0>   bstlocklessqueue.h:193
namespace f4m_141d1cfc0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_2();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_2()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace f4m_141d1cfc0
