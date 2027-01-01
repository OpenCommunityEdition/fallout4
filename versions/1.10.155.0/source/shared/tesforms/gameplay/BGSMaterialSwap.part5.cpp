#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1402d8640
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSMaterialSwap::Entry,BSTDefaultScatterTable<BSFixedString,BGSMaterialSwap::Entry> > >::GetAt   bsthashmap.h:211
namespace f4m_1402d8650 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1402d8650

// @f4 0x1402d86f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_1402d8700 {
// A wrapper whose first field is the object passed to the setup helper.
struct Source {
    void* object;
};

// The receiver keeps the cached state at offset 0x20.
struct Target {
    int unk00;
    int unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    void* cached;
};

extern "C" {
void BSCRC32_GenerateCRC(int* result, void* object, int flags);
void BSTScatterTableKernel_GetAt(Target* target, void* cached, int result, Source* source, void* extra);
}

extern "C" void BSTScatterTableBase_GetAtImpl(Target* target, Source* source, void* extra)
{
    int result;
    BSCRC32_GenerateCRC(&result, source->object, 0);
    BSTScatterTableKernel_GetAt(target, target->cached, result, source, extra);
}
}   // namespace f4m_1402d8700
