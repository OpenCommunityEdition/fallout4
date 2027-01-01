#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <typeinfo>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>

// @f4 0x140056090
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundTagComponent const *,BGSSoundTagSet *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundTagComponent const *>,BSTScatterTableHe   bstscattertable.h:1058
namespace f4m_140056090 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    bool BSTScatterTableKernel_SetAt_2(HashEntry* table, uint32_t hash, const uint64_t& key,
                       const uint64_t& value, uint64_t* previousValue);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl(const uint64_t& key, const uint64_t& value, uint64_t* previousValue);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

void HashMap::BSTScatterTableBase_SetAtImpl(const uint64_t& key, const uint64_t& value, uint64_t* previousValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, key, value, previousValue))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_140056090

// @f4 0x140056670
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundTagComponent const *,BGSSoundTagSet *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundTagComponent const *>,BSTScatterTableHe   bstscattertable.h:1133
namespace f4m_140056670 {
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
}   // namespace f4m_140056670

// @f4 0x1400569f0
// BSTHashMapBase<BSTHashMapTraits<BGSSoundTagComponent const *,BGSSoundTagSet *,BSTDefaultScatterTable<BGSSoundTagComponent const *,BGSSoundTagSet *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_1400569f0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

bool BSTHashMapBase_RemoveAt(TableOwner* owner, void* const& key, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    void* foundValue = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->entries, hash, key, foundValue);
}
}   // namespace f4m_1400569f0

// @f4 0x140056a50
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundTagComponent const *,BGSSoundTagSet *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundTagComponent const *>,BSTScatterTable   bstscattertable.h:681
namespace f4m_140056a50 {
void BSTScatterTableKernel_ConditionalRemoveAt_2(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_2(object, source, count, context, copy);
}
}   // namespace f4m_140056a50

// @f4 0x140056a80
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundTagComponent const *,BGSSoundTagSet *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundTagComponent const *>,BSTScatterTableHe   bstscattertable.h:1150
namespace f4m_140056a80 {
extern "C" void BSCRC32_GenerateCRC(int* out, uint64_t value, int zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* p, uint32_t n, void* q, void* extra);
struct S { char pad[0x20]; void* f20; };
void BSTScatterTableBase_RemoveAtImpl(S* self, uint64_t* b, uint64_t v) {
    int tmp;
    BSCRC32_GenerateCRC(&tmp, *b, 0);
    int n = tmp;
    uint64_t local = v;
    BSTScatterTableKernel_ConditionalRemoveAt_2(self, self->f20, n, b, &local);
}
}   // namespace f4m_140056a80

// @f4 0x140056ca0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundTagComponent const *,BGSSoundTagSet *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundTagComponent const *>,BSTScatterTableHe   bstscattertable.h:1077
namespace f4m_140056ca0 {
struct HashMap_140056ca0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140056ca0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140056ca0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_140056ca0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140056ca0
