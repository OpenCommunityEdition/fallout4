#include "f4_common.h"
#include <cstring>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x140174ee0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:1133
namespace f4m_140174ef0 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t occupiedCount;
    uint32_t freeIndex;
    HashEntry* end;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, uint32_t hash, const uint64_t& key) const
    {
        HashEntry* buckets = entries;
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, void*& value) const;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

bool HashTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, void*& value) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry* entry;
    Find(entry, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140174ef0

// @f4 0x140175e70
// BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAl   bsthashmap.h:182
namespace f4m_140175e80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_140175e80

// @f4 0x140175fd0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:1077
namespace f4m_140175fe0 {
struct HashMap_140175fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140175fe0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140175fe0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140175fe0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140175fe0
