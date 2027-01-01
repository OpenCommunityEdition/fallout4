#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1422e6ac0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTDefaultScatterTable<unsigned int,BSScaleformImageLoader::TextureEntry> > >::GetAt   bsthashmap.h:211
namespace f4m_1422e6ad0 {
// bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTDefaultScatterTable<...> > >::GetAt(
//     unsigned int const& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
// src: PC_PDB_2019 0x1422e6ad0
namespace BSCRC32 { void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed); }

namespace BSScaleformImageLoader { struct TextureEntry; }

// BSTScatterTableKernel<...>
struct Kernel_1422e6ad0
{
    char pad[0x20];
    void* pTable;
    bool BSTScatterTableKernel_GetAt(void* table, unsigned int hash, const unsigned int& key, BSScaleformImageLoader::TextureEntry& value) const; // GetAt<TextureEntry>
};

struct HashMap_1422e6ad0
{
    void* vtable;
    Kernel_1422e6ad0 kernel;
    bool BSTHashMapBase_GetAt(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const;
};

bool HashMap_1422e6ad0::BSTHashMapBase_GetAt(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
{
    const Kernel_1422e6ad0& k = kernel;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);
    return k.BSTScatterTableKernel_GetAt(k.pTable, hash, aKey, aValue);
}
}   // namespace f4m_1422e6ad0

// @f4 0x1422e6b80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:1133
namespace f4m_1422e6b90 {
extern void BSCRC32_GenerateCRC(uint64_t, uint64_t, uint64_t);
extern void BSTScatterTableKernel_GetAt(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl(int64_t argument1,uint32_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  BSTScatterTableKernel_GetAt((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1422e6b90
