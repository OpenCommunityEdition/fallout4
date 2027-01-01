#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

class hknpMotion;
class hknpMotionProperties;
class hknpSolverSumVelocity;

template <int T>
struct MaxAccelerationCalculator {
    const hknpSolverSumVelocity * m_sumVels;
    const hknpMotion ** m_motions;
    hkSimdFloat32 m_frameInvDeltaTime;
    hkMxVector<T> m_maxDeltaVel;
    hkMxVector<T> m_linearVelocityCage;
};

template <int T>
struct GatherMotionIdsAndProperties {
    // TODO m_motionIds: its type differs between instantiations, such as ?
    // TODO m_motionIdsIn: its type differs between instantiations, such as ?
    hknpMotion * m_motions[4];
    const hknpMotionProperties * m_motionProperties[4];
    hknpMotion * m_allMotions;
    const hknpMotionProperties * m_allMotionProperties;
};
