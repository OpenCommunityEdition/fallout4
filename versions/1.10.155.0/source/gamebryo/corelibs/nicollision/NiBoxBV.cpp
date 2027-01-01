#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nibox.h"
#include "gamebryo/corelibs/nicollision/niboxbv.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBoxBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*this == kABV);
}

void NiBoxBV::SaveBinary(NiStream &kStream) {
    NiBoundingVolume::SaveBinary(kStream);
    m_kBox.SaveBinary(kStream);
}
