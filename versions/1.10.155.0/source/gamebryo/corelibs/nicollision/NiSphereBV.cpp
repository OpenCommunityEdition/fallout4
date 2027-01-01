#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nisphere.h"
#include "gamebryo/corelibs/nicollision/nispherebv.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiSphereBV::NiSphereBV(float fRadius, const NiPoint3 &kCenter) {
    m_kSphere.m_kCenter = kCenter;
    m_kSphere.m_fRadius = fRadius;
}

void NiSphereBV::Copy(const NiBoundingVolume &kABV) {
    m_kSphere.m_kCenter = static_cast<const NiSphereBV &>(kABV).m_kSphere.m_kCenter;
    m_kSphere.m_fRadius = static_cast<const NiSphereBV &>(kABV).m_kSphere.m_fRadius;
}

bool NiSphereBV::operator==(const NiBoundingVolume &kABV) const {
    return !kABV.Type() && static_cast<const NiSphereBV &>(kABV).m_kSphere == m_kSphere;
}

bool NiSphereBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*this == kABV);
}

bool NiSphereBV::SphereSphereTestIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0,
    const NiBoundingVolume &kABV1, const NiPoint3 &kV1) {
    NiPoint3 kDeltaC = kV1 - kV0;
    float fRadiusSumSqr = kDeltaC.SqrLength();
    NiPoint3 kDeltaV = static_cast<const NiSphereBV &>(kABV1).m_kSphere.m_kCenter - static_cast<const NiSphereBV &>(kABV0).m_kSphere.m_kCenter;
    float fRadiusSum = kDeltaV.SqrLength();
    float fC = static_cast<const NiSphereBV &>(kABV0).m_kSphere.m_fRadius + static_cast<const NiSphereBV &>(kABV1).m_kSphere.m_fRadius;
    float fA = fC * fC;
    if (fRadiusSumSqr > 0.0f) {
        float fB = kDeltaV.Dot(kDeltaC);
        if (fB <= 0.0f) {
            float scaledTime = fRadiusSumSqr * fTime;
            if (-scaledTime <= fB)
                return fRadiusSum * fRadiusSumSqr - fB * fB <= fA * fRadiusSumSqr;
            return (fB * 2.0f + scaledTime) * fTime + fRadiusSum <= fA;
        }
    }
    return fA >= fRadiusSum;
}

void NiSphereBV::LoadBinary(NiStream &kStream) {
    NiBoundingVolume::LoadBinary(kStream);
    m_kSphere.LoadBinary(kStream);
}

void NiSphereBV::SaveBinary(NiStream &kStream) {
    NiBoundingVolume::SaveBinary(kStream);
    m_kSphere.SaveBinary(kStream);
}
