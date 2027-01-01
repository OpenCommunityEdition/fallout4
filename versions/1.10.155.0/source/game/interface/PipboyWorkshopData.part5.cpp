#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x140c4a960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1133
namespace f4m_140c4a970 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c4a970
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c4a970* next;
};

struct HashMap_140c4a970
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c4a970* sentinel;
    uint64_t unk18;
    HashMapEntry_140c4a970* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140c4a970* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_140c4a970* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c4a970* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140c4a970

// @f4 0x140c4b540
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1077
namespace f4m_140c4b550 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c4b550
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c4b550* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140c4b550* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_140c4b550* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140c4b550
