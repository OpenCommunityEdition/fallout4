#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407d5a50
// BSTHashMapBase<BSTHashMapTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *> > >::GetAt   bsthashmap.h:211
namespace f4m_1407d5a60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1407d5a60

// @f4 0x1407d5ac0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:1133
namespace f4m_1407d5ad0 {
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
}   // namespace f4m_1407d5ad0

// @f4 0x1407d6470
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,BSTArray<BSSoundHandle,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableHeapAllocat   bstscattertable.h:1077
namespace f4m_1407d6480 {
struct HashMap_1407d6480
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1407d6480* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1407d6480* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1407d6480* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1407d6480
