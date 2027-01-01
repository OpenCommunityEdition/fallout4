#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverinfo.h"

inline hkSimdFloat32 hknpMotionUtil::calcCosAngularTIM(int angularTIM) {
    hkSimdFloat32 cosAngle;
    cosAngle.load<1>(&s_cosTable[angularTIM]);
    return cosAngle;
}

inline void hknpMotionUtil::convertDistanceToLinearTIM(const hknpSolverInfo &solverInfo, const hkSimdFloat32 &distance, unsigned short &linearTIM) {
    hkSimdFloat32 tim;
    tim.setMul(solverInfo.m_distanceToLinearTim, distance);
    tim.storeSaturateUint16(&linearTIM);
}

inline void hknpMotionUtil::convertVelocityToLinearTIM(const hknpSolverInfo &solverInfo, const hkVector4f &linearVelocity, unsigned short &linearTIM) {
    const hkSimdFloat32 speed = linearVelocity.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 tim;
    tim.setMul(solverInfo.m_distanceToLinearTim, solverInfo.m_deltaTime);
    tim.mul(speed);
    tim.storeSaturateUint16(&linearTIM);
}
