#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <x3daudio.h>
#include <xaudio2.h>
#include <cstring>
#include "MemoryManager.h"
#include <pshpack4.h>
#include <poppack.h>
#include "BSTEventSink.h"
#include <type_traits>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141b00180
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:1133
namespace f4m_141b00190 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry140B00190 {
    uint32_t key;
    float value;
    BSTScatterTableEntry140B00190* next;
};

struct BSTScatterTableBase140B00190 {
    uint8_t pad00[0x4];
    uint32_t bucketCount;
    uint8_t pad08[0x8];
    BSTScatterTableEntry140B00190* sentinel;
    uint8_t pad18[0x8];
    BSTScatterTableEntry140B00190* pTable;

    bool GetAtImpl(const uint32_t& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x141b00190
bool BSTScatterTableBase140B00190::GetAtImpl(const uint32_t& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aKey, 0);

    BSTScatterTableEntry140B00190* result = 0;
    BSTScatterTableEntry140B00190* buckets = pTable;
    if (buckets) {
        BSTScatterTableEntry140B00190* entry = buckets + (hash & (bucketCount - 1));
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
}   // namespace f4m_141b00190

// @f4 0x141b00910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:1077
namespace f4m_141b00920 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141b00920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141b00920* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_141b00920* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_141b00920* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_141b00920
