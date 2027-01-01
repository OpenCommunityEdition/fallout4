#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <windows.h>
#include <new>

// @f4 0x141b95950
// BSTScatterTableBase<BSTScatterTableTraits<NiObject *,NiObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject    bstscattertable.h:1133
namespace f4m_141b95960 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141b95960

// @f4 0x141b96100
// BSTScatterTableBase<BSTScatterTableTraits<NiObject *,NiObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject    bstscattertable.h:1077
namespace f4m_141b96110 {
struct HashMap_141b96110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141b96110* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141b96110* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_141b96110* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141b96110

// @f4 0x141b96190
// BSTScatterTableBase<BSTScatterTableTraits<NiObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *,bool   bstscattertable.h:1077
namespace f4m_141b961a0 {
struct HashMap_141b961a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141b961a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141b961a0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_141b961a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141b961a0
