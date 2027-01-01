#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/types/color/hkcolor.h"

unsigned int hkColor::rgbFromChars(unsigned char aucValue, unsigned char aucValue2, unsigned char aucValue3, unsigned char aucValue4) {
    return (((aucValue4 << 8) + aucValue << 8) + aucValue2 << 8) + aucValue3;
}

unsigned int hkColor::getRandomColor(hkPseudoRandomGenerator &arPseudoRandomGenerator) {
    float fRandReal01 = arPseudoRandomGenerator.getRandReal01();
    float fRandReal012 = arPseudoRandomGenerator.getRandReal01();
    return rgbFromFloats(fRandReal01, fRandReal012, arPseudoRandomGenerator.getRandReal01(), 1.0f);
}

unsigned int hkColor::getPaletteColor(int aiValue, unsigned char aucValue) {
    return (s_colorTable[aiValue & 0x1F] & 0xFFFFFF) | aucValue << 24;
}
