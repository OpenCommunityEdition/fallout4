#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nisphere.h"
#include "gamebryo/corelibs/nicollision/nispherebv.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiSphereBV::SaveBinary(NiStream &kStream) {
    NiBoundingVolume::SaveBinary(kStream);
    m_kSphere.SaveBinary(kStream);
}
