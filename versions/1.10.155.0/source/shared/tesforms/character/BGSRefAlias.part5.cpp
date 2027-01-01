#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14057f620
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_14057f630 {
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

    bool BSTScatterTableKernel_GetAt_5(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_5(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_14057f630

// @f4 0x14057f790
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14057f7a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// One 24-byte slot of the table: key, value, then the chain link (null while free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;  // 0x08
    MapEntry* next;  // 0x10
};

// Scatter table on the game heap (BSTHashMap layout).
struct HeapHashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
    void* sentinel;      // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_2(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage);
};


// Destroys every used slot with the given routine and empties the table, freeing the slot storage when asked to.
void HeapHashMap::BSTScatterTableBase_KillTable_2(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage)
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                destroy(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            GameHeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_14057f7a0

// @f4 0x14057f850
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,B   bstscattertable.h:962
namespace f4m_14057f860 {
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
struct HashCleanupSlot
{
    void* key;
    void* value;
    HashCleanupSlot* next;
};
typedef void (*DestroyHashEntry)(HashCleanupSlot*, void**);
// src: reasoned name; destroys occupied hash slots and optionally frees storage.
void ClearHashSlotStorage(void* table, DestroyHashEntry destroy, bool releaseStorage)
{
    char* state = static_cast<char*>(table);
    HashCleanupSlot* slot = *reinterpret_cast<HashCleanupSlot**>(state + 0x20);
    if (slot) {
        unsigned int remaining = *reinterpret_cast<unsigned int*>(state + 4);
        while (remaining) {
            --remaining;
            if (slot->next) {
                destroy(slot, &slot->value);
                slot->next = 0;
            }
            ++slot;
        }
        if (releaseStorage) {
            void* allocation = *reinterpret_cast<void**>(state + 0x20);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
            *reinterpret_cast<unsigned int*>(state + 4) = 0;
            *reinterpret_cast<void**>(state + 0x20) = 0;
        }
    } else {
        *reinterpret_cast<unsigned int*>(state + 4) = 0;
    }
    unsigned int capacity = *reinterpret_cast<unsigned int*>(state + 4);
    *reinterpret_cast<unsigned int*>(state + 8) = capacity;
    *reinterpret_cast<unsigned int*>(state + 0xc) = capacity;
}
}   // namespace f4m_14057f860

// @f4 0x14057fc10
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_14057fc20 {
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

void BSTScatterTableBase_KillTable_7(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14057fc20

// @f4 0x14057fd90
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_14057fda0 {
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

void BSTScatterTableBase_KillTable_9(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14057fda0

// @f4 0x14057ff10
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14057ff20 {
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

void BSTScatterTableBase_KillTable_11(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14057ff20

// @f4 0x1405827c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_1405827d0 {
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

void BSTScatterTableKernel_NoOpFunctor_9(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor_9(entry, &entry->owner);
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
}   // namespace f4m_1405827d0

// @f4 0x140582880
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,B   bstscattertable.h:1024
namespace f4m_140582890 {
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

void BSTScatterTableKernel_NoOpFunctor_12(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor_12(entry, &entry->owner);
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
}   // namespace f4m_140582890

// @f4 0x140582c40
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_140582c50 {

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

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_7(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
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

}   // namespace f4m_140582c50

// @f4 0x140582dc0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1024
namespace f4m_140582dd0 {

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

void BSTScatterTableKernel_NoOpFunctor_7(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_9(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->owner);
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

}   // namespace f4m_140582dd0

// @f4 0x140582f40
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_140582f50 {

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

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_11(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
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

}   // namespace f4m_140582f50

// @f4 0x140583d10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583d20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583d20

// @f4 0x140583db0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583dc0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583dc0

// @f4 0x140583e50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583e60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_9(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583e60

// @f4 0x1405842d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405842e0 {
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
}   // namespace f4m_1405842e0

// @f4 0x140584410
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584420 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140584420

// @f4 0x140584490
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405844a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405844a0

// @f4 0x140584510
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140584520

// @f4 0x140584a40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_140584a50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_11(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140584a50

// @f4 0x140585550
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140585560 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_9()
{
}
}   // namespace f4m_140585560

// @f4 0x140585560
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:148
namespace f4m_140585570 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_12()
{
}
}   // namespace f4m_140585570

// @f4 0x1405855b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_1405855c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_1405855c0

// @f4 0x1405855d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:148
namespace f4m_1405855e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_1405855e0

// @f4 0x1405855f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140585600 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140585600

// @f4 0x140585740
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,TESContainer *>::QKey   bstscattertable.h:1615
namespace f4m_140585750 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_5(void* self) { return self; }
}   // namespace f4m_140585750

// @f4 0x1405857a0
// BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1405857b0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_5(void* self) { return self; }
}   // namespace f4m_1405857b0

// @f4 0x140585860
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:163
namespace f4m_140585870 {
extern void* DAT_1437143a8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143a8.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1437143a8;
}
}   // namespace f4m_140585870

// @f4 0x140585870
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:163
namespace f4m_140585880 {
extern void* DAT_1437143ac;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143ac.
void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return &DAT_1437143ac;
}
}   // namespace f4m_140585880

// @f4 0x1405858c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:163
namespace f4m_1405858d0 {
extern void* DAT_1437143c0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c0.
void* BSTScatterTableKernel_QTerminatorAddr_7()
{
    return &DAT_1437143c0;
}
}   // namespace f4m_1405858d0

// @f4 0x1405858e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:163
namespace f4m_1405858f0 {
extern void* DAT_1437143c8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c8.
void* BSTScatterTableKernel_QTerminatorAddr_9()
{
    return &DAT_1437143c8;
}
}   // namespace f4m_1405858f0

// @f4 0x140585900
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:163
namespace f4m_140585910 {
extern void* DAT_1437143b0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b0.
void* BSTScatterTableKernel_QTerminatorAddr_11()
{
    return &DAT_1437143b0;
}
}   // namespace f4m_140585910

// @f4 0x140585920
// BGSRefAlias::QType   bgsrefalias.h:234
namespace f4m_140585930 {
class BSFixedString;
class BGSRefAlias;
extern const BSFixedString BGSRefAlias_Type;

// src: RTTI identifies BGSRefAlias at BGSRefAlias_QType_f. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefAlias_QType(const BGSRefAlias*)
{
    return BGSRefAlias_Type;
}
}   // namespace f4m_140585930

// @f4 0x140585960
// BGSBaseAlias::QUsesNames   bgsbasealias.h:92
namespace f4m_140585970 {
struct Object_140585970
{
    uint32_t BGSBaseAlias_QUsesNames() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 14; // 0x1C
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t Object_140585970::BGSBaseAlias_QUsesNames() const
{
    return flag;
}
}   // namespace f4m_140585970

// @f4 0x1405859b0
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,TESContainer *>::QValue   bstscattertable.h:1616
namespace f4m_1405859c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859c0

// @f4 0x140585a10
// BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140585a20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a20
