#include "havok/common/base/types/color/hkcolor.h"

unsigned int hkColor::getPaletteColor(int aiValue, unsigned char aucValue) {
    return (s_colorTable[aiValue & 0x1F] & 0xFFFFFF) | aucValue << 24;
}
