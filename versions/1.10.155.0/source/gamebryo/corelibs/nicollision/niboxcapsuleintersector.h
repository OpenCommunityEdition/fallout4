#pragma once
#include "gamebryo/corelibs/nicollision/niintersector.h"

class NiBoxBV;
class NiBoxCapsuleIntersector;
class NiCapsuleBV;
class NiPoint3;

class NiBoxCapsuleIntersector : public NiIntersector {
public:
    NiBoxCapsuleIntersector(const NiBoxBV &kBox, const NiCapsuleBV &kCapsule, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
private:
    NiBoxCapsuleIntersector &operator=(const NiBoxCapsuleIntersector &);
    virtual float Pseudodistance(const NiPoint3 &kV0, const NiPoint3 &kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3 &kV0, const NiPoint3 &kV1);
    const NiBoxBV &m_kBox;
    const NiCapsuleBV &m_kCapsule;
    float m_fInvRadiusSqr;
    float m_afParameter[3];
};
