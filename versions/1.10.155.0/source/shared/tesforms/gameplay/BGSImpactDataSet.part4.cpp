#include "f4_common.h"
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>
#include <atomic>
#include <stddef.h>

// @f4 0x1404af630
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_1404af640 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1404af640
{
    uint64_t key;
    uint64_t value;
    HashEntry_1404af640* next;
};

struct HashMap_1404af640
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1404af640* sentinel;
    uint64_t unk18;
    HashEntry_1404af640* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1404af640* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1404af640* found = nullptr;
    if (map->entries) {
        HashEntry_1404af640* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1404af640

// @f4 0x1404af7a0
// BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *,BGSImpactData *,BSTDefaultScatterTable<BGSMaterialType const *,BGSImpactData *> > >::GetValue   bsthashmap.h:394
namespace f4m_1404af7b0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_1404af7b0

// @f4 0x1404af7c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1369
namespace f4m_1404af7d0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_1404af7d0

// @f4 0x1404affc0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1077
namespace f4m_1404affd0 {
struct HashMap_1404affd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1404affd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1404affd0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1404affd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1404affd0
