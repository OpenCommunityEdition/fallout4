#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <emmintrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"

// @f4 0x141cbe5d0
// BSTScatterTableBase<BSTScatterTableTraits<void const *,BSCompoundFrustum *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_141cbe5e0 {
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
}   // namespace f4m_141cbe5e0

// @f4 0x141cbe950
// BSTHashMapBase<BSTHashMapTraits<void const *,BSCompoundFrustum *,BSTDefaultScatterTable<void const *,BSCompoundFrustum *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141cbe960 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141cbe960
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141cbe960
{
	void*           vtbl;   // 00
	Table_141cbe960 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_141cbe960::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_141cbe960* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141cbe960

// @f4 0x141cbe9b0
// BSTScatterTableKernel<BSTScatterTableTraits<void const *,BSCompoundFrustum *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void const *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:681
namespace f4m_141cbe9c0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141cbe9c0

// @f4 0x141cbe9e0
// BSTScatterTableBase<BSTScatterTableTraits<void const *,BSCompoundFrustum *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1150
namespace f4m_141cbe9f0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141cbe9f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_141cbe9f0::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_141cbe9f0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141cbe9f0

// @f4 0x141cbed20
// BSTScatterTableBase<BSTScatterTableTraits<void const *,BSCompoundFrustum *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_141cbed30 {
struct HashMap_141cbed30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141cbed30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141cbed30* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141cbed30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141cbed30
