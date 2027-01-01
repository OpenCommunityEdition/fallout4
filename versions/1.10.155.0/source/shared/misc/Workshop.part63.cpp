#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14021f120
// Workshop::AggregateItemAndCount<TESBoundObject>   workshop.cpp:7666
namespace f4m_14021f130 {
struct Entry {
    void* item;
    uint32_t count;
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry* begin() const { return empty() ? 0 : static_cast<Entry*>(data); }
    Entry* end() const { return empty() ? 0 : static_cast<Entry*>(data) + size; }

    void Workshop_AggregateItemAndCount(void* item, uint32_t count);
};

void ScrapArray::Workshop_AggregateItemAndCount(void* item, uint32_t count)
{
    if (!item || !count) {
        return;
    }

    for (Entry& e : *this) {
        if (e.item == item) {
            e.count += count;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != 0xffffffff) {
        Entry* slot = (Entry*)((uint8_t*)data + (uint64_t)index * sizeof(Entry));
        if (slot) {
            slot->item = item;
            slot->count = count;
        }
    }
}
}   // namespace f4m_14021f130

// @f4 0x14021f1e0
// Workshop::AggregateItemAndCount<TESForm>   workshop.cpp:7666
namespace f4m_14021f1f0 {
// addr: 0x14021f1f0
// src: reasoned from PC_PDB_2019 0x14021f1f0
// Workshop::AggregateItemAndCount<TESForm>(arArray, apItem, aCount)

class TESForm;
class BSScrapArrayAllocator;

struct Tuple_14021f1f0
{
    TESForm* first;     // 0x00
    uint32_t second;    // 0x08
};

struct ScrapArray_14021f1f0
{
    void* allocator;            // 0x00
    Tuple_14021f1f0* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

void Workshop_AggregateItemAndCount_2(ScrapArray_14021f1f0& arArray, TESForm* apItem, uint32_t aCount)
{
    if (!apItem || !aCount)
        return;

    Tuple_14021f1f0* pIter = arArray.base.size == 0 ? 0 : arArray.data;
    Tuple_14021f1f0* pEnd = arArray.base.size == 0 ? 0 : arArray.data + arArray.base.size;
    for (; pIter != pEnd; ++pIter)
    {
        if (pIter->first == apItem)
        {
            pIter->second += aCount;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(&arArray));
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.capacity, sizeof(Tuple_14021f1f0));
    if (index != 0xffffffff)
    {
        Tuple_14021f1f0* pEntry = &arArray.data[index];
        if (pEntry)
        {
            pEntry->first = apItem;
            pEntry->second = aCount;
        }
    }
}
}   // namespace f4m_14021f1f0

// @f4 0x14021f640
// ClearArray<Workshop::WorkshopMenuNode,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_14021f650 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct OwnedEntry {
    unsigned char pad[0x10];
    unsigned char member[8];
};
void Workshop_WorkshopMenuNode_Clear(OwnedEntry*) throw();
void BSTArray_dtor(void*) throw();

struct OwnedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
};

void ClearArray_3(OwnedEntryArray* self, bool freeBlock)
{
    OwnedEntry** it = self->entries.size == 0 ? 0 : (OwnedEntry**)self->allocator.data;
    OwnedEntry** last = self->entries.size == 0 ? 0 : (OwnedEntry**)self->allocator.data + self->entries.size;
    for (; it != last; ++it) {
        OwnedEntry* entry = *it;
        if (entry) {
            Workshop_WorkshopMenuNode_Clear(entry);
            BSTArray_dtor(entry->member);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(entry, false);
        }
    }
    if (self->allocator.data) {
        if (freeBlock)
            self->allocator.Deallocate();
        self->entries.size = 0;
    }
}
}   // namespace f4m_14021f650

// @f4 0x14021f8d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:606
namespace f4m_14021f8e0 {
struct ScatterTableEntry14021f8e0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry14021f8e0* next;
};

struct ScatterTable14021f8e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14021f8e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14021f8e0(ScatterTable14021f8e0* table, ScatterTableEntry14021f8e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14021f8e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14021f8e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14021f8e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14021f8e0

// @f4 0x14021f9a0
// BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapA   bstscattertable.h:606
namespace f4m_14021f9b0 {
// Two-part key: equal when both halves are equal.  src: reasoned (compare from use)
struct ScatterTableKey14021f9b0
{
    uint32_t first;
    uint32_t second;
    bool operator==(const ScatterTableKey14021f9b0& other) const { return first == other.first && second == other.second; }
};

struct ScatterTableEntry14021f9b0
{
    ScatterTableKey14021f9b0 key;
    ScatterTableEntry14021f9b0* next;
};

struct ScatterTable14021f9b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14021f9b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14021f9b0(ScatterTable14021f9b0* table, ScatterTableEntry14021f9b0* entries, uint32_t hash, const ScatterTableKey14021f9b0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14021f9b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14021f9b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14021f9b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14021f9b0
