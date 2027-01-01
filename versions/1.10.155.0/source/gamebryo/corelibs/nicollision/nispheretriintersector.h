#pragma once
#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nicollision/nitrigon.h"

class NiPoint3;
class NiSphereBV;
class NiSphereTriIntersector;

class NiSphereTriIntersector : public NiIntersector {
public:
    NiSphereTriIntersector(const NiSphereBV &kSphere, const NiPoint3 &kP0, const NiPoint3 &kP1, const NiPoint3 &kP2, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
private:
    NiSphereTriIntersector &operator=(const NiSphereTriIntersector &);
    virtual float Pseudodistance(const NiPoint3 &kV0, const NiPoint3 &kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3 &kV0, const NiPoint3 &kV1);
    const NiSphereBV &m_kSphere;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    float m_fParameter0;
    float m_fParameter1;
};
