#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x140bc0100
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStri   bstscattertable.h:1098
namespace f4m_140bc0110 {
// BSTScatterTableBase_SetAtIfNotPresentImpl: inserts a key and its value into a scatter table keyed by 64-bit values, growing the table while an
// attempt reports it full (0); the caller's out flag is passed on to each attempt. Returns whether the final attempt
// reported 1.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; 0 when it has none. The last argument is a one-byte out flag.
    uint32_t BSTScatterTableKernel_SetAtIfNotPresent(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    bool BSTScatterTableBase_SetAtIfNotPresentImpl(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    uint32_t result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, key, value, flag)) == 0)
        BSTScatterTableBase_Rehash();
    return result == 1;
}
}   // namespace f4m_140bc0110
