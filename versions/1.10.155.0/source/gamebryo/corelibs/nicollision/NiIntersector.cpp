#include <float.h>
#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

NiIntersector::NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold,
    int iMaxIterations) : m_kContactPoint(FLT_MAX, FLT_MAX, FLT_MAX), m_kContactNormal(FLT_MAX, FLT_MAX, FLT_MAX) {
    m_iMaxIterations = iMaxIterations;
    m_fInvDerivativeTimeStep = 1.0f / fDerivativeTimeStep;
    m_fMaxTime = fMaxTime;
    m_fDerivativeTimeStep = fDerivativeTimeStep;
    m_eIntersectionType = IT_INVALID;
    m_fContactTime = FLT_MAX;
    m_fPseudodistanceThreshold = fPseudodistanceThreshold;
}

NiIntersector::~NiIntersector() {
}

void NiIntersector::Test(const NiPoint3 &kV0, const NiPoint3 &kV1) {
    Find(kV0, kV1);
}

NiIntersector::IntersectionType NiIntersector::GetIntersectionType() const {
    return m_eIntersectionType;
}

float NiIntersector::GetContactTime() const {
    return m_fContactTime;
}

const NiPoint3 &NiIntersector::GetContactPoint() const {
    return m_kContactPoint;
}

const NiPoint3 &NiIntersector::GetContactNormal() const {
    return m_kContactNormal;
}
