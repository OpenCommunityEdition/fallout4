#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <malloc.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x14060f360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Slider *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1133
namespace f4m_14060f370 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14060f370
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14060f370* next;
};

struct HashMap_14060f370
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14060f370* sentinel;
    uint64_t unk18;
    HashMapEntry_14060f370* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_14060f370* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_14060f370* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14060f370* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_14060f370

// @f4 0x14060f490
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAl   bstscattertable.h:1133
namespace f4m_14060f4a0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14060f4a0
{
    uint64_t key;
    uint64_t value;
    HashEntry_14060f4a0* next;
};

struct HashMap_14060f4a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14060f4a0* sentinel;
    uint64_t unk18;
    HashEntry_14060f4a0* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(HashMap_14060f4a0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14060f4a0* found = nullptr;
    if (map->entries) {
        HashEntry_14060f4a0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_14060f4a0
