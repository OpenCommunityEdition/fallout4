#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1427d9330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:1133
namespace f4m_1427d9340 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1427d9340
{
    uint64_t key;
    uint64_t value;
    HashEntry_1427d9340* next;
};

struct HashMap_1427d9340
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1427d9340* sentinel;
    uint64_t unk18;
    HashEntry_1427d9340* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1427d9340* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1427d9340* found = nullptr;
    if (map->entries) {
        HashEntry_1427d9340* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1427d9340

// @f4 0x1427d9830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:1077
namespace f4m_1427d9840 {
struct HashMap_1427d9840
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1427d9840* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1427d9840* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1427d9840* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1427d9840
