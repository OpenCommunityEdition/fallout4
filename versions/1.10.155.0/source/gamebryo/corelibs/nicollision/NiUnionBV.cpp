#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/niunionbv.h"

bool NiUnionBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*const_cast<NiUnionBV *>(this) == kABV);
}

NiBoundingVolume *NiUnionBV::Clone() const {
    return new NiUnionBV(*this);
}
