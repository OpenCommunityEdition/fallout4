#pragma once
#include "gamebryo/corelibs/nicollision/niintersector.h"

class NiCapsuleBV;
class NiCapsuleCapsuleIntersector;
class NiPoint3;

class NiCapsuleCapsuleIntersector : public NiIntersector {
public:
    NiCapsuleCapsuleIntersector(const NiCapsuleBV &kCapsule0, const NiCapsuleBV &kCapsule1, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
private:
    NiCapsuleCapsuleIntersector &operator=(const NiCapsuleCapsuleIntersector &);
    virtual float Pseudodistance(const NiPoint3 &kV0, const NiPoint3 &kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3 &kV0, const NiPoint3 &kV1);
    const NiCapsuleBV &m_kCapsule0;
    const NiCapsuleBV &m_kCapsule1;
    float m_fInvRadiusSumSqr;
    float m_fParameter0;
    float m_fParameter1;
};
