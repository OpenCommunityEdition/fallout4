#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x14264bd60
// ?IsSystemActive@GlobalInfo@bnet@@QEBA_NW4BNetServer@2@@Z
namespace f4m_14264bd70 {
// src: PC_PDB_2019 0x14264bd70

// One word of bit flags, held inside a larger game object.
struct SmallBitset_14264bd70
{
    uint32_t words[1];                 // 0x00
};

struct BitsetOwner_14264bd70
{
    unsigned char unk00[0x1a948];      // fields before the bit flags
    SmallBitset_14264bd70 bits;        // 0x1a948
};

extern BitsetOwner_14264bd70* bnet_g_bnet;

bool bnet_GlobalInfo_IsSystemActive(int, int position)
{
    size_t pos = (size_t)position;
    if (pos >= 20)
        std::_Xout_of_range("invalid bitset<N> position");
    return (bnet_g_bnet->bits.words[pos / 32] & (1u << (pos % 32))) != 0;
}
}   // namespace f4m_14264bd70

// @f4 0x14264bda0
// ?IsSystemActive@InternalBNet@bnet@@QEBA_NW4BNetServer@2@@Z
namespace f4m_14264bdb0 {
struct Object_14264bdb0
{
    bool bnet_InternalBNet_IsSystemActive(int position) const;

    uint8_t        unk00[0x1a948];
    std::bitset<20> flags; // 0x1a948
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object_14264bdb0::bnet_InternalBNet_IsSystemActive(int position) const
{
    return flags.test(position);
}
}   // namespace f4m_14264bdb0
