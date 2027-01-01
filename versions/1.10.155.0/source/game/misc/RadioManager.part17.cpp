#include "f4_common.h"
#include <math.h>
#include "BSPointerHandle.h"
#include <xmmintrin.h>
#include <cmath>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <new>

// @f4 0x140cd1b20
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1133
namespace f4m_140cd1b30 {
// src: PC_PDB_2019 0x140cd1b30

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    float key;                  // +0x00
    int value;                  // +0x04
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(float const& aKey, int& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, float const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(float const& aKey, int& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned int const&>(aKey), 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->value;
    return result;
}
}   // namespace f4m_140cd1b30
