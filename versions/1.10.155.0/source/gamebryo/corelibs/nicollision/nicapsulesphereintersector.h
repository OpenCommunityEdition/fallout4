#pragma once
#include "gamebryo/corelibs/nicollision/niintersector.h"

class NiCapsuleBV;
class NiCapsuleSphereIntersector;
class NiPoint3;
class NiSphereBV;

class NiCapsuleSphereIntersector : public NiIntersector {
public:
    NiCapsuleSphereIntersector(const NiCapsuleBV &kCapsule, const NiSphereBV &kSphere, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
private:
    NiCapsuleSphereIntersector &operator=(const NiCapsuleSphereIntersector &);
    virtual float Pseudodistance(const NiPoint3 &kV0, const NiPoint3 &kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3 &kV0, const NiPoint3 &kV1);
    const NiCapsuleBV &m_kCapsule;
    const NiSphereBV &m_kSphere;
    float m_fInvRadiusSumSqr;
    float m_fParameter;
};
