#pragma once
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3util.h"

inline void hkpStableBallSocketSchema::setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &maxLinearImpulse, const hkSimdFloat32 &maxAngularImpulse, const hkSimdFloat32 &breachImpulse, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB) {
    m_data0.setAll(breachImpulse);
    m_data0.setComponent<2>(maxLinearImpulse);
    m_data1.set(erp, maxAngularImpulse, fA, fB);
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getMaximumLinearImpulse() const {
    return m_data0.getComponent<2>();
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getBreachImpulse() const {
    return m_data0.getComponent<3>();
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getErp() const {
    return m_data1.getComponent<0>();
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getMaximumAngularImpulse() const {
    return m_data1.getComponent<1>();
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getInertiaScaleA() const {
    return m_data1.getComponent<2>();
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getInertiaScaleB() const {
    return m_data1.getComponent<3>();
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getArmLengthA() const {
    return m_armVecA.getComponent<3>();
}

inline const hkSimdFloat32 hkpStableBallSocketSchema::getArmLengthB() const {
    return m_armVecB.getComponent<3>();
}

// The direction of an arm, and its length in w. An arm without a length points along x.
inline void hkpStableBallSocketSchema::setArms(const hkVector4f &vArmA, const hkVector4f &vArmB) {
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();

    hkSimdFloat32 armLenA = vArmA.lengthSquared<3>();
    hkSimdFloat32 armLenB = vArmB.lengthSquared<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);

    const hkSimdFloat32 invArmLenA = armLenA.sqrtInverse();
    const hkSimdFloat32 invArmLenB = armLenB.sqrtInverse();
    hkVector4f dA;
    dA.setMul(vArmA, invArmLenA);
    hkVector4f dB;
    dB.setMul(vArmB, invArmLenB);
    dA.setSelect(cmpA, dA, hkVector4f::getConstant<HK_QUADREAL_1000>());
    dB.setSelect(cmpB, dB, hkVector4f::getConstant<HK_QUADREAL_1000>());

    m_armVecA.setXYZ_W(dA, armLenA * invArmLenA);
    m_armVecB.setXYZ_W(dB, armLenB * invArmLenB);
}

inline void hkpDeformableLinSchema::setPivots(const hkVector4f &vArmA, const hkVector4f &vArmB) {
    m_pivotA.setXYZ_W(vArmA, vArmA.length<3>());
    m_pivotB.setXYZ_W(vArmB, vArmB.length<3>());
}

inline void hkpDeformableAngSchema::setPivots(const hkRotationf &pivotLocalA, const hkRotationf &pivotLocalB) {
    m_coreFromPivotA.setAndNormalize(pivotLocalA);
    m_coreFromPivotB.setAndNormalize(pivotLocalB);
}

inline void hkpDeformableLinSchema::setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &tau, const hkSimdFloat32 &initialDistance, const hkSimdFloat32 &maxDistance) {
    m_ultimateStrengthDiag.setW(tau);
    m_ultimateStrengthOffDiag.setW(erp);
    m_offsetA.setW(initialDistance);
    m_offsetB.setW(maxDistance);
}

inline void hkpDeformableAngSchema::setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &tau, const hkSimdFloat32 &cosInitialAngle, const hkSimdFloat32 &cosMaxAngle) {
    m_yieldStrengthDiag.setW(tau);
    m_yieldStrengthOffDiag.setW(erp);
    m_ultimateStrengthDiag.setW(cosInitialAngle);
    m_ultimateStrengthOffDiag.setW(cosMaxAngle);
}

inline const hkSimdFloat32 hkpDeformableLinSchema::getErp() const {
    return m_ultimateStrengthOffDiag.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableLinSchema::getTau() const {
    return m_ultimateStrengthDiag.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableLinSchema::getInitialDistance() const {
    return m_offsetA.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableLinSchema::getMaxDistance() const {
    return m_offsetB.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableLinSchema::getArmLengthA() const {
    return m_pivotA.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableLinSchema::getArmLengthB() const {
    return m_pivotB.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableAngSchema::getTau() const {
    return m_yieldStrengthDiag.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableAngSchema::getErp() const {
    return m_yieldStrengthOffDiag.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableAngSchema::getCosInitialAngle() const {
    return m_ultimateStrengthDiag.getComponent<3>();
}

inline const hkSimdFloat32 hkpDeformableAngSchema::getCosMaxAngle() const {
    return m_ultimateStrengthOffDiag.getComponent<3>();
}

inline void hkpDeformableLinSchema::setStrength(const hkSimdFloat32 &timeStep, const hkSymmetricMatrix3Impl<float> &yieldStrength, const hkSymmetricMatrix3Impl<float> &ultimateStrength) {
    hkSymmetricMatrix3 impulse;
    impulse.setMul(timeStep, yieldStrength);
    m_yieldStrengthDiag = impulse.m_diag;
    m_yieldStrengthOffDiag = impulse.m_offDiag;
    impulse.setMul(timeStep, ultimateStrength);
    m_ultimateStrengthDiag = impulse.m_diag;
    m_ultimateStrengthOffDiag = impulse.m_offDiag;
}

inline void hkpDeformableAngSchema::setStrength(const hkSimdFloat32 &timeStep, const hkSymmetricMatrix3Impl<float> &yieldStrength, const hkSymmetricMatrix3Impl<float> &ultimateStrength) {
    hkSymmetricMatrix3 impulse;
    impulse.setMul(timeStep, yieldStrength);
    m_yieldStrengthDiag = impulse.m_diag;
    m_yieldStrengthOffDiag = impulse.m_offDiag;
    impulse.setMul(timeStep, ultimateStrength);
    m_ultimateStrengthDiag = impulse.m_diag;
    m_ultimateStrengthOffDiag = impulse.m_offDiag;
}

// Between the yield and the ultimate strength in the direction of the movement, by how much of the way to the maximum distance is done.
inline void hkpDeformableLinSchema::computeMaxImpulse(const hkVector4f &vMovementDir, hkVector4f &vMaxLinImpulseOut) const {
    const hkSimdFloat32 dSq = vMovementDir.lengthSquared<3>();
    const hkSimdFloat32 invD = dSq.sqrtInverse();
    hkVector4f vDir;
    vDir.setMul(vMovementDir, invD);
    vDir.setSelect(dSq.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()), vDir, hkVector4f::getConstant<HK_QUADREAL_1000>());

    const hkSimdFloat32 d = invD * dSq;
    const hkSimdFloat32 d0 = getInitialDistance();
    const hkSimdFloat32 dErr = d - d0;

    hkVector4f yieldImpulse;
    hkVector4f ultimateImpulse;
    hkSymmetricMatrix3 yieldStrength;
    yieldStrength.m_diag = m_yieldStrengthDiag;
    yieldStrength.m_offDiag = m_yieldStrengthOffDiag;
    hkSymmetricMatrix3 ultimateStrength;
    ultimateStrength.m_diag = m_ultimateStrengthDiag;
    ultimateStrength.m_offDiag = m_ultimateStrengthOffDiag;
    hkSymmetricMatrixUtil::_multiply(yieldStrength, vDir, yieldImpulse);
    yieldImpulse.setAbs(yieldImpulse);
    hkSymmetricMatrixUtil::_multiply(ultimateStrength, vDir, ultimateImpulse);
    ultimateImpulse.setAbs(ultimateImpulse);
    hkSimdFloat32 distScale;
    distScale.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(d, getMaxDistance());

    hkSimdFloat32 u;
    u.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), distScale - getTau());
    u.zeroIfFalse(dErr.greaterZero());
    vMaxLinImpulseOut.setInterpolate(yieldImpulse, ultimateImpulse, u);
}

// The same for a rotation, whose axis has the length of the sine of half the angle.
inline void hkpDeformableAngSchema::computeMaxImpulse(const hkVector4f &vRotationAxis, hkVector4f &vMaxAngImpulseOut) const {
    const hkSimdFloat32 sinHalfSq = vRotationAxis.lengthSquared<3>();
    const hkSimdFloat32 invSinHalf = sinHalfSq.sqrtInverse();
    hkVector4f u;
    u.setMul(vRotationAxis, invSinHalf);
    u.setSelect(sinHalfSq.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()), u, hkVector4f::getConstant<HK_QUADREAL_1000>());

    const hkSimdFloat32 cosA = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - (sinHalfSq + sinHalfSq);
    const hkSimdFloat32 cosA0 = getCosInitialAngle();
    const hkSimdFloat32 cosAMax = getCosMaxAngle();
    const hkSimdFloat32 sinHalfAMaxSq = (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - cosAMax) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();

    hkVector4f yieldImpulse;
    hkVector4f ultimateImpulse;
    hkSymmetricMatrix3 yl;
    yl.m_diag = m_yieldStrengthDiag;
    yl.m_offDiag = m_yieldStrengthOffDiag;
    hkSymmetricMatrix3 ul;
    ul.m_diag = m_ultimateStrengthDiag;
    ul.m_offDiag = m_ultimateStrengthOffDiag;
    hkSymmetricMatrixUtil::_multiply(yl, u, yieldImpulse);
    yieldImpulse.setAbs(yieldImpulse);
    hkSymmetricMatrixUtil::_multiply(ul, u, ultimateImpulse);
    ultimateImpulse.setAbs(ultimateImpulse);
    hkSimdFloat32 angleFactor;
    angleFactor.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(sinHalfSq, sinHalfAMaxSq);

    angleFactor.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), angleFactor - getTau());
    angleFactor.zeroIfFalse(cosA.less(cosA0));
    vMaxAngImpulseOut.setInterpolate(yieldImpulse, ultimateImpulse, angleFactor);
}

inline hkSimdFloat32 hkpStableStiffSpringSchema::getErp() const {
    return m_data0.getComponent<3>();
}

inline const hkSimdFloat32 hkpStableStiffSpringSchema::getArmLengthA() const {
    return m_armVecA.getComponent<3>();
}

inline const hkSimdFloat32 hkpStableStiffSpringSchema::getArmLengthB() const {
    return m_armVecB.getComponent<3>();
}

inline hkSimdFloat32 hkpStableStiffSpringSchema::getMinRestLength() const {
    return m_data0.getComponent<1>();
}

inline hkSimdFloat32 hkpStableStiffSpringSchema::getMaxRestLength() const {
    return m_data0.getComponent<2>();
}

inline void hkpStableStiffSpringSchema::setErp(const hkSimdFloat32 &erp) {
    m_data0.setW(erp);
}

inline void hkpStableStiffSpringSchema::setArms(const hkVector4f &vArmA, const hkVector4f &vArmB) {
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

    const hkSimdFloat32 armLenA = vArmA.length<3>();
    const hkSimdFloat32 armLenB = vArmB.length<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);

    hkSimdFloat32 invArmLenA;
    invArmLenA.setReciprocal(armLenA);
    hkSimdFloat32 invArmLenB;
    invArmLenB.setReciprocal(armLenB);
    hkVector4f dA;
    dA.setMul(vArmA, invArmLenA);
    hkVector4f dB;
    dB.setMul(vArmB, invArmLenB);
    dA.setSelect(cmpA, dA, hkVector4f::getConstant<HK_QUADREAL_1000>());
    dB.setSelect(cmpB, dB, hkVector4f::getConstant<HK_QUADREAL_1000>());

    m_armVecA.setXYZ_W(dA, armLenA);
    m_armVecB.setXYZ_W(dB, armLenB);
}

inline void hkpStableStiffSpringSchema::setRestLenghts(const hkSimdFloat32 &minLength, const hkSimdFloat32 &maxLength) {
    m_data0.setComponent<1>(minLength);
    m_data0.setComponent<2>(maxLength);
}

inline void hkpStableAngularSchema3d::setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &maxAngImpulse) {
    m_data.set(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), erp, maxAngImpulse, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}

inline hkSimdFloat32 hkpStableAngularSchema3d::getErp() const {
    return m_data.getComponent<1>();
}

inline hkSimdFloat32 hkpStableAngularSchema3d::getMaximumAngularImpulse() const {
    return m_data.getComponent<2>();
}
