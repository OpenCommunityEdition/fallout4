#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/qtransform/hkqtransform.h"

inline void hknpMotion::operator=(const hknpMotion &other) {
    hkString::memCpy16NonEmpty(this, &other, sizeof(hknpMotion) >> 4);
}

inline void hknpMotion::reset() {
    hkString::memSet16<sizeof(hknpMotion)>(this, &hkVector4f::getZero());
    m_orientation.setIdentity();
    m_cellIndex = 0xFF;
    m_motionPropertiesId = hknpMotionPropertiesId(0);
}

inline void hknpMotion::_getPointVelocity(const hkVector4f &position, hkVector4f &velocity) const {
    hkVector4f arm;
    arm.setSub(position, getCenterOfMassInWorld());
    hkVector4f angularVelocity;
    _getAngularVelocity(angularVelocity);
    hkVector4f v;
    v.setCross(angularVelocity, arm);
    velocity.setAdd(v, m_linearVelocity);
}

inline void hknpMotion::getInverseInertiaLocal(hkVector4f &invInertiaOut) const {
    invInertiaOut.load<4>(m_inverseInertia);
}

inline void hknpMotion::getInertiaLocal(hkVector4f &inertiaOut) const {
    hkVector4f inverseInertia;
    getInverseInertiaLocal(inverseInertia);
    inertiaOut.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(inverseInertia);
}

inline hkSimdFloat32 hknpMotion::getInverseMass() const {
    hkVector4f inverseInertia;
    getInverseInertiaLocal(inverseInertia);
    return inverseInertia.getComponent<3>();
}

inline hkSimdFloat32 hknpMotion::getMass() const {
    const hkSimdFloat32 invMass = getInverseMass();
    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invMass);
    return mass;
}

// The inertia changes in proportion to the mass.
inline void hknpMotion::setInverseMass(const hkSimdFloat32 &invMass) {
    hkVector4f inverseInertia;
    getInverseInertiaLocal(inverseInertia);
    const hkSimdFloat32 oldInvMass = inverseInertia.getComponent<3>();
    hkSimdFloat32 factor;
    factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(invMass, oldInvMass);
    inverseInertia.mul(factor);
    inverseInertia.setW(invMass);
    inverseInertia.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(m_inverseInertia);
}

inline void hknpMotion::setInverseInertia(const hkVector4f &invInertia) {
    hkVector4f inverseInertia;
    getInverseInertiaLocal(inverseInertia);
    inverseInertia.setXYZ(invInertia);
    inverseInertia.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(m_inverseInertia);
}

inline void hknpMotion::setInfiniteInertiaAndMass() {
    *reinterpret_cast<unsigned __int64 *>(m_inverseInertia) = 0;
}

inline void hknpMotion::setCenterOfMassInWorld(const hkVector4f &centerOfMass) {
    m_centerOfMassAndMassFactor.setXYZ(centerOfMass);
}

inline void hknpMotion::getWorldTransform(hkQTransform &transform) const {
    transform.set(m_orientation, m_centerOfMassAndMassFactor);
}

inline bool hknpMotion::isStatic() const {
    return m_solverId == hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>(0);
}

inline unsigned int hknpMotion::isDynamic() const {
    return m_solverId.value();
}

inline bool hknpMotion::isActive() const {
    return m_solverId.isValid() && !isStatic();
}

inline bool hknpMotion::hasInfiniteMass() const {
    const unsigned __int64 zero = 0;
    return hkString::memCmp(m_inverseInertia, &zero, sizeof(zero)) == 0;
}

inline void hknpMotion::_getAngularVelocity(hkVector4f &angularVelocity) const {
    angularVelocity._setRotatedDir(m_orientation, m_angularVelocity);
}

inline void hknpMotion::_applyPointImpulse(const hkVector4f &impulse, const hkVector4f &position) {
    hkVector4f inverseInertia;
    getInverseInertiaLocal(inverseInertia);
    hkVector4f arm;
    arm.setSub(position, getCenterOfMassInWorld());
    hkVector4f angularImpulse;
    angularImpulse.setCross(arm, impulse);
    hkVector4f angularImpulseLocal;
    angularImpulseLocal._setRotatedInverseDir(m_orientation, angularImpulse);
    hkVector4f linearVelocity;
    linearVelocity.setAddMul(m_linearVelocity, impulse, inverseInertia.getComponent<3>());
    hkVector4f angularVelocity;
    angularVelocity.setAddMul(m_angularVelocity, angularImpulseLocal, inverseInertia);
    linearVelocity.zeroComponent<3>();
    angularVelocity.zeroComponent<3>();
    m_linearVelocity = linearVelocity;
    m_angularVelocity = angularVelocity;
}

inline void hknpMotion::_applyLinearImpulse(const hkVector4f &impulse) {
    m_linearVelocity.addMul(getInverseMass(), impulse);
}

inline void hknpMotion::_applyAngularImpulse(const hkVector4f &impulse) {
    hkVector4f inverseInertia;
    getInverseInertiaLocal(inverseInertia);
    hkVector4f impulseLocal;
    impulseLocal._setRotatedInverseDir(m_orientation, impulse);
    impulseLocal.mul(inverseInertia);
    m_angularVelocity.add(impulseLocal);
}

inline void hknpMotion::setLinearVelocity(const hkVector4f &velocity) {
    m_linearVelocity = velocity;
}

inline void hknpMotion::_setAngularVelocity(const hkVector4f &velocity) {
    m_angularVelocity._setRotatedInverseDir(m_orientation, velocity);
}

inline void hknpMotion::setMassFactor(const hkSimdFloat32 &factor) {
    m_centerOfMassAndMassFactor.setW(factor);
}

inline hkSimdFloat32 hknpMotion::getMassFactor() const {
    return m_centerOfMassAndMassFactor.getComponent<3>();
}
