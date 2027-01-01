#include "f4_common.h"
#include <vector>

// @f4 0x14267fdc0
// ?HexDigest@ConversionUtil@bnet@@YA_NPEBX_KPEAD1@Z
namespace f4m_14267fdd0 {
extern char DAT_142ec4358[8];
extern char DAT_142ec4360[8];
extern uint8_t DAT_142ec4368;

// src: PC_PDB_2019 0x14267fdd0
bool bnet_ConversionUtil_HexDigest(const void* src, size_t len, void* dst, size_t dstSize)
{
    char table[17];
    memcpy(table, DAT_142ec4358, 8);
    memcpy(table + 8, DAT_142ec4360, 8);
    table[16] = static_cast<char>(DAT_142ec4368);

    if (dstSize < len * 2) {
        return false;
    }

    const uint8_t* s = static_cast<const uint8_t*>(src);
    uint8_t* d = static_cast<uint8_t*>(dst);

    for (size_t i = 0; i < len; ++i) {
        uint8_t b = s[i];
        d[i * 2] = static_cast<uint8_t>(table[b >> 4]);
        d[i * 2 + 1] = static_cast<uint8_t>(table[b & 0x0F]);
    }

    return true;
}
}   // namespace f4m_14267fdd0
