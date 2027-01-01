#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nibox.h"
#include "gamebryo/corelibs/nicollision/niboxbv.h"
#include "gamebryo/corelibs/nicollision/niboxcapsuleintersector.h"
#include "gamebryo/corelibs/nicollision/nicapsulebv.h"
#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiBoxBV::Copy(const NiBoundingVolume &kABV) {
    SetBox(static_cast<const NiBoxBV &>(kABV).m_kBox);
}

bool NiBoxBV::operator==(const NiBoundingVolume &kABV) const {
    return kABV.Type() == 1 && static_cast<const NiBoxBV &>(kABV).m_kBox == m_kBox;
}

bool NiBoxBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*this == kABV);
}

bool NiBoxBV::BoxCapsuleTestIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kV0, const NiBoundingVolume &kBV1,
    const NiPoint3 &kV1) {
    float fCx = static_cast<const NiBoxBV &>(kBV1).m_kBox.m_kCenter.x - static_cast<const NiBoxBV &>(kBV0).m_kBox.m_kCenter.x;
    float fCy = static_cast<const NiBoxBV &>(kBV1).m_kBox.m_kCenter.y - static_cast<const NiBoxBV &>(kBV0).m_kBox.m_kCenter.y;
    float fCz = static_cast<const NiBoxBV &>(kBV1).m_kBox.m_kCenter.z - static_cast<const NiBoxBV &>(kBV0).m_kBox.m_kCenter.z;
    float fValue = fCy * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[0].y + fCx * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[0].x + fCz * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[0].z;
    float fOtherValue = fCy * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[1].y + fCx * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[1].x + fCz * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[1].z;
    float fNewValue = fCy * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[2].y + fCx * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[2].x + fCz * static_cast<const NiBoxBV &>(kBV0).m_kBox.m_akAxis[2].z;
    if ((fValue < 0.0f ? -fValue : fValue) <= static_cast<const NiBoxBV &>(kBV0).m_kBox.m_afExtent[0]
        && (fOtherValue < 0.0f ? -fOtherValue : fOtherValue) <= static_cast<const NiBoxBV &>(kBV0).m_kBox.m_afExtent[1]
        && (fNewValue < 0.0f ? -fNewValue : fNewValue) <= static_cast<const NiBoxBV &>(kBV0).m_kBox.m_afExtent[2])
        return true;
    NiBoxCapsuleIntersector kIntersector(static_cast<const NiBoxBV &>(kBV0), *reinterpret_cast<const NiCapsuleBV *>(&kBV1), fTime,
        0.001f, 0.0001f, 32);
    kIntersector.Test(kV0, kV1);
    return kIntersector.GetIntersectionType() == NiIntersector::IT_OVERLAP
        || kIntersector.GetIntersectionType() == NiIntersector::IT_CONTACT;
}

NiBoundingVolume *NiBoxBV::Clone() const {
    return new NiBoxBV(*this);
}

void NiBoxBV::LoadBinary(NiStream &kStream) {
    NiBoundingVolume::LoadBinary(kStream);
    m_kBox.LoadBinary(kStream);
}

void NiBoxBV::SaveBinary(NiStream &kStream) {
    NiBoundingVolume::SaveBinary(kStream);
    m_kBox.SaveBinary(kStream);
}
