#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x1402dddc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_1402dddd0 {
// Computes the CRC32 of a 32-bit key (BSCRC32<uint32_t>).
void BSCRC32_GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);

// One bucket of a BSTScatterTable<uint32_t, void*>.
struct ScatterTableEntry
{
    uint32_t key;              // 00
    void* value;               // 08
    ScatterTableEntry* next;   // 10
};

// A BSTScatterTable keyed by uint32_t with pointer values.
struct PointerScatterTable
{
    bool GetValue(const uint32_t& key, void*& value);

    uint32_t pad00;            // 00
    uint32_t capacity;         // 04
    uint32_t free;             // 08
    uint32_t good;             // 0C
    ScatterTableEntry* sentinel; // 10
    void* allocator;           // 18
    ScatterTableEntry* entries;  // 20
};

// src: reasoned name (BSTScatterTable lookup: CRC32 of the key, bucket walk to the end-of-chain sentinel,
// copies the value out when found).
bool PointerScatterTable::GetValue(const uint32_t& key, void*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    ScatterTableEntry* found = 0;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result) {
        value = found->value;
    }
    return result;
}
}   // namespace f4m_1402dddd0

// @f4 0x1402de750
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_1402de760 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1402de760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402de760* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_1402de760* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_1402de760* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_1402de760
