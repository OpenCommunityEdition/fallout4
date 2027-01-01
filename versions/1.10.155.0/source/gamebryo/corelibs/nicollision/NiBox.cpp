#include "gamebryo/corelibs/nicollision/nibox.h"

bool NiBox::operator!=(const NiBox &kBox) const {
    bool bResult = *this == kBox;
    return bResult == false;
}
