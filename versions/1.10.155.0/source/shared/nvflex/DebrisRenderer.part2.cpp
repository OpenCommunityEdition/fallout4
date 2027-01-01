#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140267640
// BSTHashMapBase<BSTHashMapTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTDefaultScatterTable<TESObjectCELL *,NiPointer<NVFlex::DebrisNode> > > >::GetAt   bsthashmap.h:211
namespace f4m_140267650 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140267650

// @f4 0x140267700
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectCELL *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1133
namespace f4m_140267710 {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool BSTScatterTableKernel_GetAt(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* value);
    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::BSTScatterTableBase_GetAtImpl(const uint64_t& key, MapValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_GetAt(entries, hash, key, value);
}
}   // namespace f4m_140267710
