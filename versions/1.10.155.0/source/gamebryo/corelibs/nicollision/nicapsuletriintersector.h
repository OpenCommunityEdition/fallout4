#pragma once
#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nicollision/nitrigon.h"

class NiCapsuleBV;
class NiCapsuleTriIntersector;
class NiPoint3;

class NiCapsuleTriIntersector : public NiIntersector {
public:
    NiCapsuleTriIntersector(const NiCapsuleBV & kCapsule, const NiPoint3 & kP0, const NiPoint3 & kP1, const NiPoint3 & kP2, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
private:
    NiCapsuleTriIntersector & operator=(const NiCapsuleTriIntersector &);
    virtual float Pseudodistance(const NiPoint3 & kV0, const NiPoint3 & kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3 & kV0, const NiPoint3 & kV1);
    const NiCapsuleBV & m_kCapsule;  // 0x40
    NiTrigon m_kTri;  // 0x48
    float m_fInvRadiusSqr;  // 0x6c
    float m_fParameter0;  // 0x70
    float m_fParameter1;  // 0x74
};
