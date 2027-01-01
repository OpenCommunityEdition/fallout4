#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <float.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <cstdint>

// @f4 0x140760450
// IsInArray<unsigned int,ArrayEqualFunctor<unsigned int,unsigned int>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:305
namespace f4m_140760460 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_140760460(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140760460

// @f4 0x1407604b0
// IsInArray<unsigned int,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:310
namespace f4m_1407604c0 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_1407604c0(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_1407604c0

// @f4 0x1407609d0
// RemoveFirstEqualFast<unsigned int,ArrayEqualFunctor<unsigned int,unsigned int>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:454
namespace f4m_1407609e0 {
// Layout of the array object this routine operates on.
struct ArrayStub {
    BSTArrayHeapAllocator allocator;  // data + capacity
    BSTArrayBase base;                // element count
};

// Removes the first element equal to *value by moving the last element into
// its slot, then shrinking the array. Returns whether a match was removed.
bool RemoveFirstEqualFast_f(ArrayStub* arr, const uint32_t* value)
{
    uint32_t count = arr->base.size;
    BSTArrayBase* base = &arr->base;
    int found = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1)
            break;
        if (((uint32_t*)arr->allocator.data)[i] == *value)
            found = (int)i;
    }
    if (found != -1) {
        uint32_t moveCount = 1;
        uint32_t remaining = count - (uint32_t)found - 1;
        if (remaining < moveCount)
            moveCount = remaining;
        uint32_t newCount = count - moveCount;
        base->MoveItems(arr->allocator.data, (uint32_t)found, newCount, moveCount, 4);
        --base->size;
    }
    return found != -1;
}
}   // namespace f4m_1407609e0

// @f4 0x140764180
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ObstacleTaskData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_140764190 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140764190

// @f4 0x140764210
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ObstacleTaskData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_140764220 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140764220
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140764220* next;
};

struct HashMap_140764220
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140764220* sentinel;
    uint64_t unk18;
    HashMapEntry_140764220* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_140764220* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140764220* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140764220* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140764220

// @f4 0x140765fe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,ObstacleTaskData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_140765ff0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140765ff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140765ff0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140765ff0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_140765ff0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140765ff0
