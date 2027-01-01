#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140c17bb0
// BSTScatterTableBase<BSTScatterTableTraits<enum ENUM_FORM_ID,enum ENUM_FORM_ID,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum ENUM_FORM_ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1098
namespace f4m_140c17bc0 {
// BSTScatterTableBase_SetAtIfNotPresentImpl: inserts a 32-bit key into a scatter table: the key is hashed (BSCRC32_GenerateCRC_2), then the insert at that
// hash (BSTScatterTableKernel_SetAtIfNotPresent, with the two given values) is tried; while it reports the table full (0), the table grows
// (BSTScatterTableBase_Rehash_2) and the insert is tried again. The answer is whether the insert answered 1. The table is a private
// stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words until include/ has it.

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class ScatterTable
{
public:
    struct Entry;

    bool BSTScatterTableBase_SetAtIfNotPresentImpl(const uint32_t& key, void* first, void* second);
    uint32_t BSTScatterTableKernel_SetAtIfNotPresent(Entry* entries, uint32_t hash, const uint32_t& key, void* first, void* second);
    void BSTScatterTableBase_Rehash_2();   // grows the table

    uint8_t unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl(const uint32_t& key, void* first, void* second)
{
    uint32_t hash = HashKey(key);
    uint32_t result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, key, first, second);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_2();
        result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, key, first, second);
    }
    return result == 1;
}
}   // namespace f4m_140c17bc0
