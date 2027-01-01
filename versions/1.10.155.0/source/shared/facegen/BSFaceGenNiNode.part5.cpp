#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x140686bb0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiAVObject *>::BSTScatterTableDefaultKVStorage<BSFixedString,NiAVObject *>   bstscattertable.h:1611
namespace f4m_140686bc0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140686bc0

// @f4 0x140686be0
// BSTScatterTableEntry<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_140686bf0 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_140686bf0

// @f4 0x140687030
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntr   bstscattertable.h:209
namespace f4m_140687040 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140687040

// @f4 0x140687110
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_140687120 {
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
}   // namespace f4m_140687120

// @f4 0x140687650
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_140687660 {
struct HashMap_140687660
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140687660* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140687660* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140687660* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140687660
