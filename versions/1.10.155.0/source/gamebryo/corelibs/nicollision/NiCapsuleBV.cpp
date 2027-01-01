#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicapsulebv.h"

bool NiCapsuleBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*this == kABV);
}

NiBoundingVolume *NiCapsuleBV::Clone() const {
    return new NiCapsuleBV(*this);
}
