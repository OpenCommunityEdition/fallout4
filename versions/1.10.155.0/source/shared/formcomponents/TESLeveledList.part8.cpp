#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14015f430
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_14015f440 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14015f440
{
    uint64_t key;
    uint64_t value;
    HashEntry_14015f440* next;
};

struct HashMap_14015f440
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14015f440* sentinel;
    uint64_t unk18;
    HashEntry_14015f440* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_14015f440* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14015f440* found = nullptr;
    if (map->entries) {
        HashEntry_14015f440* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_14015f440

// @f4 0x14015fad0
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_14015fae0 {
struct HashMap_14015fae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14015fae0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14015fae0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14015fae0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14015fae0
