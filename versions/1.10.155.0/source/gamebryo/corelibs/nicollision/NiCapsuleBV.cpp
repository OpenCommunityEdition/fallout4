#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicapsule.h"
#include "gamebryo/corelibs/nicollision/nicapsulebv.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiCapsuleBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*this == kABV);
}

NiBoundingVolume *NiCapsuleBV::Clone() const {
    return new NiCapsuleBV(*this);
}

void NiCapsuleBV::LoadBinary(NiStream &stream) {
    NiBoundingVolume::LoadBinary(stream);
    m_kCenter.LoadBinary(stream);
    m_kAxis.LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fExtent);
    NiStreamLoadBinary(stream, m_kCapsule.m_fRadius);
    CalculateCapsule();
}

void NiCapsuleBV::SaveBinary(NiStream &stream) {
    NiBoundingVolume::SaveBinary(stream);
    m_kCenter.SaveBinary(stream);
    m_kAxis.SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fExtent);
    NiStreamSaveBinary(stream, m_kCapsule.m_fRadius);
}
