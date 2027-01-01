#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140c1a1c0
// BSTScatterTableBase<BSTScatterTableTraits<int,PipboyInventoryData::ItemEntry *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<i   bstscattertable.h:1133
namespace f4m_140c1a1d0 {
struct Entry140c1a1d0 {
    uint32_t key;
    uint32_t unk04;
    void* value;
    Entry140c1a1d0* next;
};

struct Table140c1a1d0 {
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[0x8];
    Entry140c1a1d0* sentinel;
    uint8_t unk18[0x8];
    Entry140c1a1d0* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks the key up in the table and copies its value out when present.
bool BSTScatterTableBase_GetAtImpl(Table140c1a1d0* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    Entry140c1a1d0* found = nullptr;
    if (table->entries) {
        Entry140c1a1d0* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool present = found != nullptr;
    if (present)
        *value = found->value;
    return present;
}
}   // namespace f4m_140c1a1d0

// @f4 0x140c1a610
// BSTHashMapBase<BSTHashMapTraits<int,PipboyInventoryData::ItemEntry *,BSTDefaultScatterTable<int,PipboyInventoryData::ItemEntry *> > >::GetValue   bsthashmap.h:394
namespace f4m_140c1a620 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c1a620
