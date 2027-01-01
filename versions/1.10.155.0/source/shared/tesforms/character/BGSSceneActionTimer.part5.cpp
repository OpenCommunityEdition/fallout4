#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <memory>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14059e420
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionTimer const *,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionTimer const *>,BSTScatterTableHeapAl   bstscattertable.h:1133
namespace f4m_14059e430 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

struct HashEntry_14059e430 {
    const void *key;    
    uint16_t value;     
    uint8_t unk0a[6];   
    HashEntry_14059e430 *next;    
};

struct HashTable_14059e430 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_14059e430 *end;       
    uint64_t unk018;      
    HashEntry_14059e430 *buckets;   
};

bool BSTScatterTableBase_GetAtImpl(HashTable_14059e430 *table, const void **key, uint16_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry_14059e430 *found = 0;
    HashEntry_14059e430 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_14059e430 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14059e430

// @f4 0x14059eb10
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionTimer const *,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionTimer const *>,BSTScatterTableHeapAl   bstscattertable.h:1077
namespace f4m_14059eb20 {
struct HashMap_14059eb20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14059eb20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14059eb20* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14059eb20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14059eb20
