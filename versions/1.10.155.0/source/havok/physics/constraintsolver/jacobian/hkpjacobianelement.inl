#pragma once
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"

template <class ACCUMULATOR_PTR>
inline hkSimdFloat32 hkp1Lin2AngJacobian::computeDiag(const hkVector4f &linear, const hkVector4f &angularA, const hkVector4f &angularB,
                                                      ACCUMULATOR_PTR const &mA, ACCUMULATOR_PTR const &mB) {
    hkVector4f diagA;
    diagA.setMul(angularA, angularA);
    hkVector4f diagB;
    diagB.setMul(angularB, angularB);
    diagA.mul(mA->m_invMasses);
    diagB.mul(mB->m_invMasses);
    hkVector4f mass;
    mass.setAdd(mA->m_invMasses, mB->m_invMasses);
    mass.setMax(mass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f diag;
    diag.setAdd(diagA, diagB);
    diag.setXYZ_W(diag, mass);
    return diag.horizontalAdd<4>();
}

inline hkSimdFloat32 hkp1Lin2AngJacobian::getDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB) const {
    hkVector4f diagA;
    diagA.setMul(m_angular[0], m_angular[0]);
    hkVector4f diagB;
    diagB.setMul(m_angular[1], m_angular[1]);
    diagA.mul(mA.m_invMasses);
    diagB.mul(mB.m_invMasses);
    hkVector4f mass;
    mass.setAdd(mA.m_invMasses, mB.m_invMasses);
    mass.setMax(mass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f diag;
    diag.setAdd(diagA, diagB);
    diag.setXYZ_W(diag, mass);
    return diag.horizontalAdd<4>();
}

inline hkSimdFloat32 hkp2AngJacobian::getAngularDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB) const {
    hkVector4f diagA;
    diagA.setMul(m_angular[0], m_angular[0]);
    hkVector4f diagB;
    diagB.setMul(m_angular[1], m_angular[1]);
    diagA.mul(mA.m_invMasses);
    diagB.mul(mB.m_invMasses);
    diagA.add(diagB);
    return diagA.horizontalAdd<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
}

inline hkSimdFloat32 hkp1Lin2AngJacobian::getNonDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB, const hkp1Lin2AngJacobian &jacB) const {
    hkVector4f linear;
    linear.setMul(jacB.m_linear0, m_linear0);
    hkVector4f angularB;
    angularB.setMul(jacB.m_angular[1], m_angular[1]);
    angularB.mul(mB.m_invMasses);
    hkVector4f angularA;
    angularA.setMul(jacB.m_angular[0], m_angular[0]);
    angularA.mul(mA.m_invMasses);
    angularA.add(angularB);
    hkVector4f linearB;
    linearB.setMul(mB.m_invMasses.getComponent<3>(), linear);
    hkVector4f linearA;
    linearA.setMul(mA.m_invMasses.getComponent<3>(), linear);
    linearA.add(linearB);
    angularA.add(linearA);
    return angularA.horizontalAdd<3>();
}

inline hkSimdFloat32 hkp1Lin2AngJacobian::getNonDiagSameObjects(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB,
                                                                const hkp1Lin2AngJacobian &jacB) const {
    return getNonDiag(mA, mB, jacB);
}

inline hkSimdFloat32 hkp1Lin2AngJacobian::getNonDiagDifferentObjects(const hkpVelocityAccumulator &mA, const hkp1Lin2AngJacobian &jacB) const {
    hkVector4f linear;
    linear.setMul(jacB.m_linear0, m_linear0);
    hkVector4f angular;
    angular.setMul(jacB.m_angular[0], m_angular[0]);
    angular.mul(mA.m_invMasses);
    hkVector4f sum;
    sum.setMul(mA.m_invMasses.getComponent<3>(), linear);
    sum.add(angular);
    return sum.horizontalAdd<3>();
}

inline hkSimdFloat32 hkp2Lin2AngJacobian::getDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB, const hkSimdFloat32 &leverageRatio) const {
    hkVector4f diagA;
    diagA.setMul(m_angular[0], m_angular[0]);
    hkVector4f diagB;
    diagB.setMul(m_angular[1], m_angular[1]);
    diagA.mul(mA.m_invMasses);
    diagB.mul(mB.m_invMasses);
    diagA.add(diagB);
    const hkSimdFloat32 mass = mB.m_invMasses.getComponent<3>() * (leverageRatio * leverageRatio) + mA.m_invMasses.getComponent<3>();
    return diagA.horizontalAdd<3>() + (mass + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
}
