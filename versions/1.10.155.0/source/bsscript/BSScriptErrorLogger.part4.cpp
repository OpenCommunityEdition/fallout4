#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14270c900
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScript::ErrorLogger::PerThreadErrorCounts,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1133
namespace f4m_14270c910 {
struct Value_14270c910
{
    uint32_t a, b, c;
};

struct Entry_14270c910
{
    uint32_t key;               // 0x00
    Value_14270c910 value;      // 0x04
    Entry_14270c910* next;      // 0x10
};

struct Table_14270c910
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry_14270c910* sentinel;  // 0x10
    char pad18[8];
    Entry_14270c910* entries;   // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry_14270c910* Find_14270c910(Table_14270c910* table, Entry_14270c910* entries, uint32_t hash, const uint32_t* key)
{
    Entry_14270c910* result = 0;
    if (entries)
    {
        Entry_14270c910* entry = &entries[hash & (table->capacity - 1)];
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

bool BSTScatterTableBase_GetAtImpl(Table_14270c910* table, const uint32_t* key, Value_14270c910* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    Entry_14270c910* entry = Find_14270c910(table, table->entries, hash, key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_14270c910
