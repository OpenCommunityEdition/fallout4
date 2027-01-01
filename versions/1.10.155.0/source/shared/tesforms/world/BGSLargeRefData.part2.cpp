#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140377b80
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTDefaultScatterTable<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask> > > >::GetAt   bsthashmap.h:211
namespace f4m_140377b90 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140377b90
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140377b90
{
	void*           vtbl;   // 00
	Table_140377b90 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_140377b90::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_140377b90* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140377b90

// @f4 0x140377ca0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,B   bstscattertable.h:1133
namespace f4m_140377cb0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140377cb0

// @f4 0x140377d30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1133
namespace f4m_140377d40 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct HashEntry;
struct MapValue;

// Hash map keyed by 32-bit values; the bucket array sits at 0x20.
struct HashMap
{
    uint8_t header[0x20];
    HashEntry* entries;  // 0x20

    bool BSTScatterTableKernel_GetAt_2(HashEntry* buckets, uint32_t hash, const uint32_t* key, MapValue** value);
    bool BSTScatterTableBase_GetAtImpl_2(const uint32_t* key, MapValue** value);
};

// Hashes the key and looks it up, copying the value out on success.
bool HashMap::BSTScatterTableBase_GetAtImpl_2(const uint32_t* key, MapValue** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_2(entries, hash, key, value);
}
}   // namespace f4m_140377d40

// @f4 0x140378900
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,B   bstscattertable.h:1077
namespace f4m_140378910 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140378910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140378910* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140378910* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140378910* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140378910
