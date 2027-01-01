#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <string.h>
#include <emmintrin.h>
#include <type_traits>

// @f4 0x140819e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:1133
namespace f4m_140819e80 {
void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);  // the CRC32 of a four-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU32 {
    uint32_t key;            // 00
    uint32_t pad04;          // 04
    void* value;             // 08
    ScatterEntryU32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with four-byte keys and pointer values).
struct ScatterTableU32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl_2(ScatterTableU32* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, *key, 0);
    ScatterEntryU32* found = 0;
    if (table->entries) {
        ScatterEntryU32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_140819e80

// @f4 0x140819f00
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_140819f10 {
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

bool BSTScatterTableBase_GetAtImpl_3(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_140819f10

// @f4 0x14081ba00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsig   bstscattertable.h:1077
namespace f4m_14081ba10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14081ba10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14081ba10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_14081ba10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_14081ba10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_14081ba10

// @f4 0x14081ba90
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,SyncData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_14081baa0 {
struct HashMap_14081baa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14081baa0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_14081baa0* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_14081baa0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_14081baa0
