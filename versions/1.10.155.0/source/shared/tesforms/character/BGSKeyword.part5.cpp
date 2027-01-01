#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140569fb0
// BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *,BGSAttractionRule *,BSTDefaultScatterTable<BGSKeyword const *,BGSAttractionRule *> > >::GetAt   bsthashmap.h:211
namespace f4m_140569fc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_140569fc0

// @f4 0x14056a020
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSAttractionRule *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_14056a030 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14056a030
{
    uint64_t key;
    uint64_t value;
    HashEntry_14056a030* next;
};

struct HashMap_14056a030
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14056a030* sentinel;
    uint64_t unk18;
    HashEntry_14056a030* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_14056a030* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14056a030* found = nullptr;
    if (map->entries) {
        HashEntry_14056a030* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_14056a030

// @f4 0x14056a590
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSAttractionRule *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_14056a5a0 {
struct HashMap_14056a5a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14056a5a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14056a5a0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14056a5a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14056a5a0
