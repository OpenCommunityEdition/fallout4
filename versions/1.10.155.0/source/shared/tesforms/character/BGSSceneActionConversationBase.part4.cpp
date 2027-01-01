#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "TESForm.h"

// @f4 0x1402c2550
// BSTScatterTableBase<BSTScatterTableTraits<TESTopic const *,BGSScene *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic const *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_1402c2560 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1402c2560
