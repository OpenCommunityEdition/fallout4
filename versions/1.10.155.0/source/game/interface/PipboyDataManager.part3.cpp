#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <new>
#include "TESForm.h"

// @f4 0x140c06d20
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:962
namespace f4m_140c06d30 {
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

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140c06d30

// @f4 0x140c07b70
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Mag   bstscattertable.h:1024
namespace f4m_140c07b80 {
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
void BSTScatterTableBase_dtor_5(Collection* object)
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
}   // namespace f4m_140c07b80

// @f4 0x140c097c0
// BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c097d0 {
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
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c097d0

// @f4 0x140c09bf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c09c00 {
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
}   // namespace f4m_140c09c00

// @f4 0x140c09f80
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<M   bstscattertable.h:148
namespace f4m_140c09f90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140c09f90

// @f4 0x140c0a040
// BSTScatterTableDefaultKVStorage<MagicItem *,PipboyObject *>::QKey   bstscattertable.h:1615
namespace f4m_140c0a050 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_140c0a050

// @f4 0x140c0a0d0
// BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140c0a0e0 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0e0

// @f4 0x140c0a180
// BSTScatterTableDefaultKVStorage<MagicItem *,PipboyObject *>::QValue   bstscattertable.h:1616
namespace f4m_140c0a190 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a190

// @f4 0x140c0a210
// BSTScatterTableEntry<MagicItem *,PipboyObject *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140c0a220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a220
