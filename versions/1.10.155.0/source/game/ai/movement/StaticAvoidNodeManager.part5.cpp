#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTEventSink.h"
#include <float.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f4f650
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1133
namespace f4m_140f4f660 {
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
}   // namespace f4m_140f4f660

// @f4 0x140f4f9f0
// BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTDefaultScatterTable<BSNavmeshInfo const *,StaticAvoidNodeArray *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140f4fa00 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140f4fa00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140f4fa00
{
	void*           vtbl;   // 00
	Table_140f4fa00 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_140f4fa00::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_140f4fa00* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140f4fa00

// @f4 0x140f4fa50
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllo   bstscattertable.h:681
namespace f4m_140f4fa60 {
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
}   // namespace f4m_140f4fa60

// @f4 0x140f4fa80
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1150
namespace f4m_140f4fa90 {
// The lookup owner keeps its bucket table at offset 0x20.  src: reasoned name
struct LookupOwner {
    void* owner;
    uint64_t generation;
    uint64_t reserved;
    uint64_t checksum;
    void* table;
};

// Hashes the key into the 32-bit value written through out.  src: modding community
void BSCRC32_GenerateCRC(uint32_t* out, const void* key, int flags, uint64_t seed);

// One table operation using the precomputed hash and an in/out result slot.  src: reasoned name
void BSTScatterTableKernel_ConditionalRemoveAt(LookupOwner* self, void* table, uint32_t hash, const void* key, uint64_t* slot);

// Hash the key, then run one table operation with the hash and caller-supplied slot.
// src: reasoned name (no RTTI or string binds this address, Q9)
void BSTScatterTableBase_RemoveAtImpl(LookupOwner* self, const void** key, uint64_t initial, uint64_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0, seed);

    uint64_t slot = initial;
    BSTScatterTableKernel_ConditionalRemoveAt(self, self->table, hash, key, &slot);
}
}   // namespace f4m_140f4fa90

// @f4 0x140f4fc80
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAlloca   bstscattertable.h:1077
namespace f4m_140f4fc90 {
struct HashMap_140f4fc90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140f4fc90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140f4fc90* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140f4fc90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140f4fc90
