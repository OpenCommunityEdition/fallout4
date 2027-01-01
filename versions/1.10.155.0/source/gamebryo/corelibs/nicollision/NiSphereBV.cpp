#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nisphere.h"
#include "gamebryo/corelibs/nicollision/nispherebv.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiSphereBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*const_cast<NiSphereBV *>(this) == kABV);
}

void NiSphereBV::LoadBinary(NiStream &kStream) {
    NiBoundingVolume::LoadBinary(kStream);
    m_kSphere.LoadBinary(kStream);
}

void NiSphereBV::SaveBinary(NiStream &kStream) {
    NiBoundingVolume::SaveBinary(kStream);
    m_kSphere.SaveBinary(kStream);
}
