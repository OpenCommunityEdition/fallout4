#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140ce8340
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:1077
namespace f4m_140ce8350 {
struct HashMap_140ce8350
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140ce8350* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140ce8350* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140ce8350* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140ce8350
