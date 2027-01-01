#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141b10440
// BSCRC32::GetCRCTable   bscrc32.cpp:19
namespace f4m_141b10450 {
extern void* uiCRCTable_f[];

void BSCRC32_GetCRCTable(void** apObject)
{
	*apObject = uiCRCTable_f;
}
}   // namespace f4m_141b10450

// @f4 0x141b10460
// BSCRC32::GenerateCRC   bscrc32.cpp:71
namespace f4m_141b10470 {
extern "C" const unsigned int uiCRCTable_f[256];

// src: PC_PDB_2019 0x141b10470
namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int len = 0;
    unsigned int crc = aInitialValue;

    if (apString)
    {
        int c;
        switch (eForceCase)
        {
        case FORCE_CASE_LOWER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = tolower(c);
                ++len;
                crc = uiCRCTable_f[(ch ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        case FORCE_CASE_UPPER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = toupper(c);
                ++len;
                crc = uiCRCTable_f[(ch ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        default:
            while ((c = *apString) != 0)
            {
                ++apString;
                ++len;
                crc = uiCRCTable_f[(c ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        }
    }

    aiCRC = crc;
    return len;
}
}
}   // namespace f4m_141b10470

// @f4 0x141b10570
// BSCRC32::GenerateCRC   bscrc32.cpp:122
namespace f4m_141b10580 {
extern "C" unsigned int uiCRCTable_f[256];   // uiCRCTable

namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0,
    kForceCaseLower = 1,
    kForceCaseUpper = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue);

// src: PC_PDB_2019 0x141b10580
unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int uiCRC = aInitialValue;
    unsigned int uiCount = 0;
    switch (eForceCase) {
    case kForceCaseLower:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = tolower(c);
            ++uiCount;
            uiCRC = uiCRCTable_f[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    case kForceCaseUpper:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = toupper(c);
            ++uiCount;
            uiCRC = uiCRCTable_f[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    default:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            ++uiCount;
            uiCRC = uiCRCTable_f[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    }
    aiCRC = uiCRC;
    return uiCount;
}
}  // namespace BSCRC32
}   // namespace f4m_141b10580

// @f4 0x141b106a0
// BSCRC32::GenerateCRC   bscrc32.cpp:170
namespace f4m_141b106b0 {
extern unsigned int uiCRCTable_f[];
namespace BSCRC32 {
    unsigned int GenerateCRC(unsigned int&,const char*,uint64_t,const char*,unsigned int);
}
// src: PC_PDB_2019 0x141b106b0
unsigned int BSCRC32::GenerateCRC(unsigned int& crc,const char* text,uint64_t length,const char* remapping,unsigned int seed) {
    unsigned int count=0;
    unsigned int currentCRC=seed;
    if(length) {
        do {
            unsigned int mapped=remapping[*text];
            --length;
            ++text;
            if(mapped==0) break;
            unsigned int shifted=currentCRC>>8;
            size_t tableIndex=mapped;
            tableIndex^=currentCRC;
            ++count;
            currentCRC=uiCRCTable_f[tableIndex & 0xff]^shifted;
        } while(length);
    }
    crc=currentCRC;
    return count;
}
}   // namespace f4m_141b106b0

// @f4 0x141b10730
// BSCRC32::GenerateCRC   bscrc32.cpp:192
namespace f4m_141b10740 {
extern const unsigned int uiCRCTable_f[256];   // uiCRCTable

// src: PC_PDB_2019
class BSCRC32 {
public:
    static void GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue);
};

// src: PC_PDB_2019 0x141b10740
void BSCRC32::GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue)
{
    const char* data = static_cast<const char*>(apData);
    unsigned int crc = aInitialValue;
    while (aiByteCount--) {
        char byte = *data++;
        crc = uiCRCTable_f[(crc ^ byte) & 0xff] ^ (crc >> 8);
    }
    aiCRC = crc;
}
}   // namespace f4m_141b10740

// @f4 0x141b10790
// BSCRC32::GenerateCRC   bscrc32.cpp:210
namespace f4m_141b107a0 {
// src: PC_PDB_2019 0x141b107a0

extern "C" extern const uint32_t uiCRCTable_f[];

void BSCRC32_GenerateCRC(uint32_t& out, uint32_t val, uint32_t seed) {
    uint32_t c = seed;
    for (int i = 0; i < 4; ++i) {
        c = uiCRCTable_f[(c ^ val) & 0xff] ^ (c >> 8);
        val >>= 8;
    }
    out = c;
}
}   // namespace f4m_141b107a0

// @f4 0x141b10820
// BSCRC32::GenerateCRC   bscrc32.cpp:229
namespace f4m_141b10830 {
namespace BSCRC32 {
extern const uint32_t uiCRCTable_f[256];   // uiCRCTable
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PC_PDB_2019 0x141b10830
// CRC-32 of the eight bytes of a 64-bit value, continuing from aInitialValue.
void BSCRC32::GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue)
{
    uint64_t crc = aInitialValue;
    for (int i = 0; i < 7; ++i) {
        crc = uiCRCTable_f[(crc ^ auiData) & 0xff] ^ (crc >> 8);
        auiData >>= 8;
    }
    uint32_t index = static_cast<uint32_t>((crc ^ auiData) & 0xff);
    aiCRC = uiCRCTable_f[index] ^ static_cast<uint32_t>(crc >> 8);
}
}   // namespace f4m_141b10830
