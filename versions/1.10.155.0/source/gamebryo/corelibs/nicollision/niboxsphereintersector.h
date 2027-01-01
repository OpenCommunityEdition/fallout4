#pragma once
#include "gamebryo/corelibs/nicollision/niintersector.h"

class NiBoxBV;
class NiBoxSphereIntersector;
class NiPoint3;
class NiSphereBV;

class NiBoxSphereIntersector : public NiIntersector {
public:
    NiBoxSphereIntersector(const NiBoxBV & kBox, const NiSphereBV & kSphere, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
private:
    NiBoxSphereIntersector & operator=(const NiBoxSphereIntersector &);
    virtual float Pseudodistance(const NiPoint3 & kV0, const NiPoint3 & kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3 & kV0, const NiPoint3 & kV1);
    const NiBoxBV & m_kBox;  // 0x40
    const NiSphereBV & m_kSphere;  // 0x48
    float m_fInvRadiusSqr;  // 0x50
    float m_afParameter[3];  // 0x54
};
