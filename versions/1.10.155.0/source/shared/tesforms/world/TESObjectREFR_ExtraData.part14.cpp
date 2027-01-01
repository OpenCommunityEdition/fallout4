#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>

// @f4 0x1404870b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1077
namespace f4m_1404870c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1404870c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1404870c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1404870c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_1404870c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1404870c0
