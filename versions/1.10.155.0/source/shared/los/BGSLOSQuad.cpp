#include "shared/los/bgslosquad.h"

void BGSLOSQuadInterior::SetData(unsigned short ausBaseHeight, unsigned short ausHeight, unsigned int auiOffset) {
    uiData = ((ausHeight - 64 & ~0xF) | auiOffset << 8) << 6 | ausBaseHeight >> 4;
}

void BGSLOSQuadExterior::SetData(unsigned short ausBaseHeight, unsigned short ausHeight, unsigned int auiOffset) {
    uiData = ((ausHeight - 64 & ~0xF) | auiOffset << 8) << 6 | ausBaseHeight >> 4;
}
