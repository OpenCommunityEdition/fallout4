#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14056bbe0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:209
namespace f4m_14056bbf0 {
// BSTScatterTableKernel_ConstructEntry: builds a table entry in place from a key, a 32-bit value and the next entry of its chain. The entry
// is a private stand-in in own words (the layout of a scatter-table entry: key, value, next).

struct TableEntry
{
    TableEntry(void* const& key, const uint32_t& value, TableEntry* next) : key(key), value(value), next(next) {}

    void* key;
    uint32_t value;
    TableEntry* next;
};

void BSTScatterTableKernel_ConstructEntry(TableEntry* where, TableEntry* next, void* const& key, const uint32_t& value)
{
    new (where) TableEntry(key, value, next);
}
}   // namespace f4m_14056bbf0

// @f4 0x14056c6e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_14056c6f0 {
struct HashMap_14056c6f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14056c6f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14056c6f0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14056c6f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14056c6f0
