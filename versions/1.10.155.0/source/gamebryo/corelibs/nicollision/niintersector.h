#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiIntersector {
public:
    enum IntersectionType {
        IT_INVALID,
        IT_EMPTY,
        IT_CONTACT,
        IT_OVERLAP,
    };
    virtual ~NiIntersector();
    virtual void Test(const NiPoint3 & kV0, const NiPoint3 & kV1);
    virtual void Find(const NiPoint3 & kV0, const NiPoint3 & kV1);
protected:
    virtual float Pseudodistance(const NiPoint3 &, const NiPoint3 &, float) const = 0;
    virtual void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &) = 0;
public:
    NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    NiIntersector::IntersectionType GetIntersectionType() const;
    float GetContactTime() const;
    const NiPoint3 & GetContactPoint() const;
    const NiPoint3 & GetContactNormal() const;
protected:
    float m_fMaxTime;  // 0x8
    float m_fDerivativeTimeStep;  // 0xc
    float m_fInvDerivativeTimeStep;  // 0x10
    float m_fPseudodistanceThreshold;  // 0x14
    int m_iMaxIterations;  // 0x18
    NiIntersector::IntersectionType m_eIntersectionType;  // 0x1c
    float m_fContactTime;  // 0x20
    NiPoint3 m_kContactPoint;  // 0x24
    NiPoint3 m_kContactNormal;  // 0x30
};
