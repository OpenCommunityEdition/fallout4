#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <limits.h>
#include <math.h>
#include "Setting.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x14049c7b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:209
namespace f4m_14049c7c0 {
void BSTScatterTableKernel_ConstructEntry_4(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c7c0

// @f4 0x14049ce10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_14049ce20 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14049ce20
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14049ce20* next;
};

struct HashMap_14049ce20
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14049ce20* sentinel;
    uint64_t unk18;
    HashMapEntry_14049ce20* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(const HashMap_14049ce20* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_14049ce20* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14049ce20* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14049ce20

// @f4 0x14049e610
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_14049e620 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14049e620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14049e620* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_14049e620* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14049e620* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_14049e620
