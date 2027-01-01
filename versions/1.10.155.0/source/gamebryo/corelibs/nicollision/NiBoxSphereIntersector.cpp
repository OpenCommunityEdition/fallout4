#include <float.h>
#include "gamebryo/corelibs/nicollision/niboxbv.h"
#include "gamebryo/corelibs/nicollision/niboxsphereintersector.h"
#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nicollision/nispherebv.h"

NiBoxSphereIntersector::NiBoxSphereIntersector(const NiBoxBV &kBox, const NiSphereBV &kSphere, float fMaxTime,
    float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) : NiIntersector(fMaxTime, fDerivativeTimeStep,
    fPseudodistanceThreshold, iMaxIterations), m_kBox(kBox), m_kSphere(kSphere),
    m_fInvRadiusSqr(1.0f / (kSphere.GetRadius() * kSphere.GetRadius())) {
    for (int i = 0; i < 3; ++i)
        m_afParameter[i] = FLT_MAX;
}
