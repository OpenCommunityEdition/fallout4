#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x140d16220
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::Add<EnchantmentItem *,int>   bstarray.inl:641
namespace f4m_140d16230 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140d16230

// @f4 0x140d16290
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::Add<EnchantmentItem *,unsigned int>   bstarray.inl:641
namespace f4m_140d162a0 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_2(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140d162a0

// @f4 0x140d16a50
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:962
namespace f4m_140d16a60 {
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
void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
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
}   // namespace f4m_140d16a60

// @f4 0x140d17570
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:1024
namespace f4m_140d17580 {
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

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, entry);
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
}   // namespace f4m_140d17580

// @f4 0x140d17a50
// BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140d17a60 {
struct MemoryManager;

struct EventSink
{
    const void* dispatch;
    void* listener;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

EventSink* BSTScatterTableEntry_scalar_deleting_destructor_2(EventSink* sink, uint32_t deleteFlags)
{
    sink->listener = 0;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140d17a60

// @f4 0x140d17b80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140d17b90 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d17b90

// @f4 0x140d17ee0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140d17ef0 {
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
}   // namespace f4m_140d17ef0

// @f4 0x140d18230
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:236
namespace f4m_140d18240 {
struct HashEntry_140d18240
{
    uint64_t value;     // 00
    HashEntry_140d18240* next;    // 08
};

struct HashTable_140d18240
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140d18240* BSTScatterTableKernel_GetNewEntry_2(HashTable_140d18240* table, HashEntry_140d18240* entries)
{
    HashEntry_140d18240* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140d18240* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140d18240

// @f4 0x140d182a0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:171
namespace f4m_140d182b0 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140d182b0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140d182b0(const Entry_140d182b0* a_it, const Entry_140d182b0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140d182b0* BSTScatterTableKernel_GetOccupied_2(Entry_140d182b0* a_begin, Entry_140d182b0* a_end)
{
    while (IsEmpty_140d182b0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140d182b0

// @f4 0x140d18300
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:217
namespace f4m_140d18310 {
void *BSTScatterTableKernel_HashToEntry_3(const void *object, void *base, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
  return static_cast<char *>(base) + index * 16;
}
}   // namespace f4m_140d18310

// @f4 0x140d18330
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:213
namespace f4m_140d18340 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140d18340

// @f4 0x140d18360
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:701
namespace f4m_140d18370 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_140d18370(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_140d18370

// @f4 0x140d183f0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:148
namespace f4m_140d18400 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140d18400

// @f4 0x140d18420
// BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_140d18430 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_140d18430

// @f4 0x140d18430
// BSTSetKeyValuePolicy<MagicItem *,MagicItem *>::QKey   bstset.h:32
namespace f4m_140d18440 {
// Returns its argument unchanged; the identity accessor.
void* BSTSetKeyValuePolicy_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140d18440

// @f4 0x140d18470
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:163
namespace f4m_140d18480 {
extern char DAT_14378a7a0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14378a7a0;
}
}   // namespace f4m_140d18480

// @f4 0x140d184a0
// BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_140d184b0 {
// Returns its argument unchanged; the identity accessor.
void* BSTScatterTableEntry_QValue_2(void* object)
{
    return object;
}
}   // namespace f4m_140d184b0

// @f4 0x140d184b0
// BSTSetKeyValuePolicy<MagicItem *,MagicItem *>::QValue   bstset.h:33
namespace f4m_140d184c0 {
void* BSTSetKeyValuePolicy_QValue(void* value)
{
    return value;
}
}   // namespace f4m_140d184c0

// @f4 0x140d18dc0
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:1077
namespace f4m_140d18dd0 {
struct HashMap_140d18dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140d18dd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140d18dd0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140d18dd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140d18dd0
