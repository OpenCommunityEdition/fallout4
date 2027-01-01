#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

// @f4 0x141bc93f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiGeometry::VertexDist,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_141bc9400 {
struct Value_141bc9400
{
    uint32_t a, b, c;
};

struct Entry_141bc9400
{
    uint32_t key;               // 0x00
    Value_141bc9400 value;      // 0x04
    Entry_141bc9400* next;      // 0x10
};

struct Table_141bc9400
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry_141bc9400* sentinel;  // 0x10
    char pad18[8];
    Entry_141bc9400* entries;   // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry_141bc9400* Find_141bc9400(Table_141bc9400* table, Entry_141bc9400* entries, uint32_t hash, const uint32_t* key)
{
    Entry_141bc9400* result = 0;
    if (entries)
    {
        Entry_141bc9400* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl(Table_141bc9400* table, const uint32_t* key, Value_141bc9400* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    Entry_141bc9400* entry = Find_141bc9400(table, table->entries, hash, key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_141bc9400
