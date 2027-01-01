#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1402da680
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_1402da690 {
struct BGSSoundCategory;

struct ScatterEntry1402da690 {
    BGSSoundCategory* key;
    float value;
    uint32_t pad0C;
    ScatterEntry1402da690* next;
};

struct ScatterTable1402da690 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0C;
    ScatterEntry1402da690* sentinel;
    uint64_t pad18;
    ScatterEntry1402da690* entries;

    bool GetAtImpl(BGSSoundCategory* const& aKey, float& aValue) const;
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1402da690
bool ScatterTable1402da690::GetAtImpl(BGSSoundCategory* const& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, (uint64_t)aKey, 0);

    ScatterEntry1402da690* result = 0;
    if (entries) {
        ScatterEntry1402da690* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_1402da690

// @f4 0x1402dabb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_1402dabc0 {
struct HashMap_1402dabc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402dabc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402dabc0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402dabc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402dabc0
