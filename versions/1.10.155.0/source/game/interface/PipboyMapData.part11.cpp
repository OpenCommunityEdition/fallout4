#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include <vector>
#include <functional>
#include <xmmintrin.h>
#include <xutility>

// @f4 0x140c2e480
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1133
namespace f4m_140c2e490 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c2e490
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c2e490* next;
};

struct HashMap_140c2e490
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c2e490* sentinel;
    uint64_t unk18;
    HashEntry_140c2e490* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_140c2e490* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140c2e490* found = nullptr;
    if (map->entries) {
        HashEntry_140c2e490* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_140c2e490

// @f4 0x140c2fdb0
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1077
namespace f4m_140c2fdc0 {
struct HashMap_140c2fdc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c2fdc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140c2fdc0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140c2fdc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140c2fdc0
