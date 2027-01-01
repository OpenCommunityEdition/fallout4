#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include "NiRefObject.h"
#include <atomic>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141cc0fb0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSAttachTechniques::BSAttachTechnique *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSAttachTechniques::BSAttachTechnique *>   bstscattertable.h:1611
namespace f4m_141cc0fc0 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141cc0fc0

// @f4 0x141cc0fe0
// BSTScatterTableEntry<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableD   bstscattertable.h:70
namespace f4m_141cc0ff0 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141cc0ff0

// @f4 0x141cc10b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:209
namespace f4m_141cc10c0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141cc10c0

// @f4 0x141cc1170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:1133
namespace f4m_141cc1180 {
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
}   // namespace f4m_141cc1180

// @f4 0x141cc1550
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:1077
namespace f4m_141cc1560 {
typedef const char* FixedString;

struct HashEntry;
struct InsertPolicy {};
struct StringValue;

struct StringTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    bool BSTScatterTableKernel_SetAt(HashEntry* entries, uint32_t hash,
                       const FixedString& key, StringValue* const& value, InsertPolicy* policy);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_2(const FixedString& key, StringValue* const& value);
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* stringEntry, uint32_t seed);


void StringTable::BSTScatterTableBase_SetAtImpl_2(const FixedString& key, StringValue* const& value)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;

    InsertPolicy policy;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, &policy))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_141cc1560
