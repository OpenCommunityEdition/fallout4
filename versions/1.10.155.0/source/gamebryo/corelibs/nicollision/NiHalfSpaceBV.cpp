#include <math.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nihalfspacebv.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiHalfSpaceBV::SetPlane(const NiPlane &kPlane) {
    float fConstant = kPlane.m_kNormal.x;
    float fLength = kPlane.m_kNormal.y;
    float fRecip = kPlane.m_kNormal.z;
    float distance = kPlane.m_fConstant;
    float length = sqrtf(fConstant * fConstant + fLength * fLength + fRecip * fRecip);
    if (length > 1e-06f) {
        float reciprocal = 1.0f / length;
        fConstant *= reciprocal;
        fLength *= reciprocal;
        fRecip *= reciprocal;
    } else {
        fConstant = 0.0f;
        fLength = 0.0f;
        fRecip = 0.0f;
        length = 0.0f;
    }
    m_kPlane.m_kNormal.x = fConstant;
    m_kPlane.m_kNormal.y = fLength;
    m_kPlane.m_kNormal.z = fRecip;
    m_kPlane.m_fConstant = distance / length;
}

void NiHalfSpaceBV::Copy(const NiBoundingVolume &kABV) {
    SetPlane(static_cast<const NiHalfSpaceBV &>(kABV).GetPlane());
}

bool NiHalfSpaceBV::operator==(const NiBoundingVolume &kABV) const {
    if (kABV.Type() != 5)
        return false;
    if (static_cast<const NiHalfSpaceBV &>(kABV).m_kPlane.m_kNormal.x != m_kPlane.m_kNormal.x
        || static_cast<const NiHalfSpaceBV &>(kABV).m_kPlane.m_kNormal.y != m_kPlane.m_kNormal.y
        || static_cast<const NiHalfSpaceBV &>(kABV).m_kPlane.m_kNormal.z != m_kPlane.m_kNormal.z
        || static_cast<const NiHalfSpaceBV &>(kABV).m_kPlane.m_fConstant != m_kPlane.m_fConstant)
        return false;
    return true;
}

bool NiHalfSpaceBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*this == kABV);
}

bool NiHalfSpaceBV::HalfSpaceSphereTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0,
    const NiBoundingVolume &kABV1, const NiPoint3 &kV1) {
    float fSignedDistance = static_cast<const NiHalfSpaceBV &>(kABV0).m_kPlane.Distance(static_cast<const NiHalfSpaceBV &>(kABV1).m_kPlane.m_kNormal);
    if (fSignedDistance >= -static_cast<const NiHalfSpaceBV &>(kABV1).m_kPlane.m_fConstant)
        return true;
    NiPoint3 kDeltaV = kV1;
    kDeltaV -= kV0;
    NiPoint3 relativeVelocity = kDeltaV;
    float fNdV = static_cast<const NiHalfSpaceBV &>(kABV0).m_kPlane.m_kNormal * relativeVelocity;
    if (fNdV <= 0.0f)
        return false;
    return fSignedDistance + fTime * fNdV >= -static_cast<const NiHalfSpaceBV &>(kABV1).m_kPlane.m_fConstant;
}

bool NiHalfSpaceBV::HalfSpaceHalfSpaceTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0,
    const NiBoundingVolume &kABV1, const NiPoint3 &kV1) {
    const NiPlane &kP = static_cast<const NiHalfSpaceBV &>(kABV0).GetPlane();
    const NiPlane &rPlane = static_cast<const NiHalfSpaceBV &>(kABV1).GetPlane();
    if (kP.GetNormal().Dot(rPlane.GetNormal()) > -0.999999f)
        return true;
    float fNdV = rPlane.GetConstant();
    float fDot = kP.GetConstant();
    if (fDot <= -fNdV)
        return true;
    NiPoint3 kDeltaV;
    kDeltaV.z = kV1.z - kV0.z;
    kDeltaV.y = kV1.y - kV0.y;
    kDeltaV.x = kV1.x - kV0.x;
    float fValue = kP.GetNormal().Dot(kDeltaV);
    if (fValue <= 0.0f)
        return false;
    return fValue * fTime - fNdV >= fDot;
}

NiBoundingVolume *NiHalfSpaceBV::Clone() const {
    NiHalfSpaceBV *pkClone = new NiHalfSpaceBV(*this);
    return pkClone;
}

NiBoundingVolume *NiHalfSpaceBV::CreateFromStream(NiStream &kStream) {
    NiHalfSpaceBV *pHalfSpaceBV = new NiHalfSpaceBV(NiPoint3::ZERO, NiPoint3::UNIT_Y);
    pHalfSpaceBV->LoadBinary(kStream);
    return pHalfSpaceBV;
}

void NiHalfSpaceBV::LoadBinary(NiStream &kStream) {
    NiBoundingVolume::LoadBinary(kStream);
    m_kPlane.LoadBinary(kStream);
    m_kCenter.LoadBinary(kStream);
}

void NiHalfSpaceBV::SaveBinary(NiStream &kStream) {
    NiBoundingVolume::SaveBinary(kStream);
    m_kPlane.SaveBinary(kStream);
    m_kCenter.SaveBinary(kStream);
}
