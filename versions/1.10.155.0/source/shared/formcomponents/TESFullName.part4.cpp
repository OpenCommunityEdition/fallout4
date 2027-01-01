#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <stddef.h>
#include <intrin.h>

// @f4 0x14015a610
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_14015a620 {
// Looks a 64-bit key up in a scatter table; when it is there, assigns its value to the given one. Returns whether
// it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A value assigned through a call (a string-like handle); a private stand-in.
class TableValue
{
public:
    void BSFixedStringCS_op_assign(const TableValue& other);  // assigns another value

    void* handle;
};

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        TableValue value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, TableValue& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, TableValue& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value.BSFixedStringCS_op_assign(result->value);
    return found;
}
}   // namespace f4m_14015a620
