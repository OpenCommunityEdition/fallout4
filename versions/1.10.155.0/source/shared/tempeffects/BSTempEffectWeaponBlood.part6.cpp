#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14073a1a0
// BSTHashMapBase<BSTHashMapTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTDefaultScatterTable<NiAVObject *,NiPointer<BSTempEffectWeaponBlood> > > >::GetAt   bsthashmap.h:211
namespace f4m_14073a1b0 {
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
}   // namespace f4m_14073a1b0

// @f4 0x14073a260
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1133
namespace f4m_14073a270 {
struct S {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t field_0x20;
};

extern "C" {
void BSCRC32_GenerateCRC(int* out, uint64_t a2, int a3);
void BSTScatterTableKernel_GetAt(S* a1, uint64_t a2, int a3, uint64_t* a4, uint64_t a5);
}

void BSTScatterTableBase_GetAtImpl(S* self, uint64_t* a2, uint64_t a3)
{
    int local;
    BSCRC32_GenerateCRC(&local, *a2, 0);
    BSTScatterTableKernel_GetAt(self, self->field_0x20, local, a2, a3);
}
}   // namespace f4m_14073a270
