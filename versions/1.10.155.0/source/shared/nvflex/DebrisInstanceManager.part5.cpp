#include "f4_common.h"
#include <cstdio>
#include <stdio.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x1402653c0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTDefaultScatterTable<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup> > > >::GetAt   bsthashmap.h:211
namespace f4m_1402653d0 {
struct MappedValue;

struct MapEntry
{
    uint64_t key;
    MappedValue* value;
    MapEntry* next;
};

struct PointerMap
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFreeIndex;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;
};

struct MapOwner
{
    void* vtable;
    PointerMap map;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(PointerMap* map, MapEntry* entries, uint32_t hash,
                   const uint64_t* key, MappedValue** value);

bool BSTHashMapBase_GetAt(MapOwner* owner, const uint64_t* key, MappedValue** value)
{
    PointerMap* map = &owner->map;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt(map, map->entries, hash, key, value);
}
}   // namespace f4m_1402653d0

// @f4 0x140265480
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:1133
namespace f4m_140265490 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashTable* table, void* const& key, void*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    return BSTScatterTableKernel_GetAt(table, table->entries, hash, key, value);
}
}   // namespace f4m_140265490
