#include <ctype.h>
#include "bscore/bscrc32.h"

static const unsigned int uiCRCTable[256];

namespace BSCRC32 {

unsigned int GenerateCRC(unsigned int &aiCRC, const char *apString, ForceCaseMode eForceCase, unsigned int aInitialValue) {
    unsigned int uilen = 0;
    unsigned int uiCRC = aInitialValue;
    if (apString) {
        int c;
        switch (eForceCase) {
        case FORCE_CASE_LOWER:
            while (c = *apString) {
                ++apString;
                int ch = tolower(c);
                ++uilen;
                uiCRC = uiCRCTable[(ch ^ uiCRC) & 0xFF] ^ uiCRC >> 8;
            }
            break;
        case FORCE_CASE_UPPER:
            while (c = *apString) {
                ++apString;
                int iValue = toupper(c);
                ++uilen;
                uiCRC = uiCRCTable[(iValue ^ uiCRC) & 0xFF] ^ uiCRC >> 8;
            }
            break;
        default:
            while (c = *apString) {
                ++apString;
                ++uilen;
                uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ uiCRC >> 8;
            }
            break;
        }
    }
    aiCRC = uiCRC;
    return uilen;
}

unsigned int GenerateCRC(unsigned int &aiCRC, const char *apString, unsigned __int64 auiNBytes, ForceCaseMode eForceCase,
    unsigned int aInitialValue) {
    unsigned int uiCRC = aInitialValue;
    unsigned int uilen = 0;
    switch (eForceCase) {
    case FORCE_CASE_LOWER:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = tolower(c);
            ++uilen;
            uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ uiCRC >> 8;
        }
        break;
    case FORCE_CASE_UPPER:
        while (auiNBytes) {
            --auiNBytes;
            int iValue = *apString++;
            if (!iValue)
                break;
            iValue = toupper(iValue);
            ++uilen;
            uiCRC = uiCRCTable[(iValue ^ uiCRC) & 0xFF] ^ uiCRC >> 8;
        }
        break;
    default:
        while (auiNBytes) {
            --auiNBytes;
            int otherC = *apString++;
            if (!otherC)
                break;
            ++uilen;
            uiCRC = uiCRCTable[(otherC ^ uiCRC) & 0xFF] ^ uiCRC >> 8;
        }
        break;
    }
    aiCRC = uiCRC;
    return uilen;
}

unsigned int GenerateCRC(unsigned int &aiCRC, const char *apString, unsigned __int64 auiNBytes, const char *apRemappingTable,
    unsigned int aInitialValue) {
    unsigned int uilen = 0;
    unsigned int uiCRC = aInitialValue;
    while (auiNBytes) {
        unsigned int mapped = apRemappingTable[*apString];
        --auiNBytes;
        ++apString;
        if (!mapped)
            break;
        unsigned int shifted = uiCRC >> 8;
        unsigned __int64 tableIndex = mapped;
        tableIndex ^= uiCRC;
        ++uilen;
        uiCRC = uiCRCTable[tableIndex & 0xFF] ^ shifted;
    }
    aiCRC = uiCRC;
    return uilen;
}

void GenerateCRC(unsigned int &aiCRC, const void *apData, unsigned int aiByteCount, unsigned int aInitialValue) {
    const char *p = static_cast<const char *>(apData);
    unsigned int uiCRC = aInitialValue;
    while (aiByteCount--) {
        char byte = *p++;
        uiCRC = uiCRCTable[(uiCRC ^ byte) & 0xFF] ^ uiCRC >> 8;
    }
    aiCRC = uiCRC;
}

void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue) {
    unsigned int uiCRC = aInitialValue;
    for (int i = 0; i < 4; ++i) {
        uiCRC = uiCRCTable[(uiCRC ^ auiData) & 0xFF] ^ uiCRC >> 8;
        auiData >>= 8;
    }
    aiCRC = uiCRC;
}

void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) {
    unsigned __int64 uiCRC = aInitialValue;
    for (int i = 0; i < 7; ++i) {
        uiCRC = uiCRCTable[(uiCRC ^ auiData) & 0xFF] ^ uiCRC >> 8;
        auiData >>= 8;
    }
    aiCRC = uiCRCTable[static_cast<unsigned int>((uiCRC ^ auiData) & 0xFF)] ^ static_cast<unsigned int>(uiCRC >> 8);
}

}  // namespace BSCRC32
