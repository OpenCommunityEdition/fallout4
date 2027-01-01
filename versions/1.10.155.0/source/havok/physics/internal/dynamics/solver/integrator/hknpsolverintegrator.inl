#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

class hknpMotion;
class hknpMotionProperties;
class hknpSolverSumVelocity;

template <int N>
struct MaxAccelerationCalculator {
    template <int N>
    void step();
    const hknpSolverSumVelocity *m_sumVels;
    const hknpMotion **m_motions;
    hkSimdFloat32 m_frameInvDeltaTime;
    hkMxVector<N> m_maxDeltaVel;
    hkMxVector<N> m_linearVelocityCage;
};

template <int N>
struct GatherMotionIdsAndProperties {
    template <int N>
    void step();
    int m_motionIds[4];
    hknpMotion *m_motions[4];
    const hknpMotionProperties *m_motionProperties[4];
    const int *m_motionIdsIn;
    hknpMotion *m_allMotions;
    const hknpMotionProperties *m_allMotionProperties;
};
