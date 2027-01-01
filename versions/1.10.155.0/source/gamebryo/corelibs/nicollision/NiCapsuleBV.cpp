#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicapsule.h"
#include "gamebryo/corelibs/nicollision/nicapsulebv.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiCapsuleBV::NiCapsuleBV(float fRadius, float fExtent, NiPoint3 kCenter, NiPoint3 kAxis) {
    m_kCenter = kCenter;
    m_kAxis = kAxis;
    m_fExtent = fExtent;
    m_kCapsule.m_fRadius = fRadius;
    CalculateCapsule();
}

void NiCapsuleBV::Copy(const NiBoundingVolume &kABV) {
    m_kCenter = static_cast<const NiCapsuleBV &>(kABV).m_kCenter;
    m_kAxis = static_cast<const NiCapsuleBV &>(kABV).m_kAxis;
    m_fExtent = static_cast<const NiCapsuleBV &>(kABV).m_fExtent;
    m_kCapsule.m_fRadius = static_cast<const NiCapsuleBV &>(kABV).m_kCapsule.m_fRadius;
    CalculateCapsule();
}

bool NiCapsuleBV::operator==(const NiBoundingVolume &kABV) const {
    return kABV.Type() == 2 && static_cast<const NiCapsuleBV &>(kABV).m_kCapsule == m_kCapsule;
}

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
