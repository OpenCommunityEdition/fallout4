#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hknpSolverVelocity_Implementation {

template <class VELOCITY, class VECTOR>
struct GetAngularVelocityAction1 {
    GetAngularVelocityAction1(const VELOCITY *velocities, VECTOR &angVelsOut) :
        m_velocities(velocities),
        m_angVelsOut(angVelsOut) {
    }

    template <int I>
    void step() {
        m_velocities[I].getAngularVelocity(const_cast<hkVector4f &>(m_angVelsOut.template getVector<I>()));
    }

    const VELOCITY *m_velocities;
    VECTOR &m_angVelsOut;
};

template <class VELOCITY, class VECTOR>
struct GetVelocitiesAction2 {
    GetVelocitiesAction2(const VELOCITY **velocities, VECTOR &linVelsOut, VECTOR &angVelsOut) :
        m_velocities(velocities),
        m_linVelsOut(linVelsOut),
        m_angVelsOut(angVelsOut) {
    }

    template <int I>
    void step() {
        m_velocities[I]->getLinearVelocity(const_cast<hkVector4f &>(m_linVelsOut.template getVector<I>()));
        m_velocities[I]->getAngularVelocity(const_cast<hkVector4f &>(m_angVelsOut.template getVector<I>()));
    }

    const VELOCITY **m_velocities;
    VECTOR &m_linVelsOut;
    VECTOR &m_angVelsOut;
};

template <class VELOCITY, class VECTOR>
struct SetVelocitiesAction2 {
    SetVelocitiesAction2(VELOCITY **velocitiesOut, const VECTOR &linVels, const VECTOR &angVels) :
        m_velocitiesOut(velocitiesOut),
        m_linVels(linVels),
        m_angVels(angVels) {
    }

    template <int I>
    void step() {
        m_velocitiesOut[I]->setVelocity(m_linVels.template getVector<I>(), m_angVels.template getVector<I>());
    }

    VELOCITY **m_velocitiesOut;
    const VECTOR &m_linVels;
    const VECTOR &m_angVels;
};

template <class VELOCITY, class VECTOR>
struct GetAllAction2 {
    GetAllAction2(const VELOCITY **velocities, VECTOR &linVelsOut, VECTOR &angVelsOut, VECTOR &invInertiasOut) :
        m_velocities(velocities),
        m_linVelsOut(linVelsOut),
        m_angVelsOut(angVelsOut),
        m_invInertiasOut(invInertiasOut) {
    }

    template <int I>
    void step() {
        m_velocities[I]->getLinearVelocity(const_cast<hkVector4f &>(m_linVelsOut.template getVector<I>()));
        m_velocities[I]->getAngularVelocity(const_cast<hkVector4f &>(m_angVelsOut.template getVector<I>()));
        m_velocities[I]->getInvInertias(const_cast<hkVector4f &>(m_invInertiasOut.template getVector<I>()));
    }

    const VELOCITY **m_velocities;
    VECTOR &m_linVelsOut;
    VECTOR &m_angVelsOut;
    VECTOR &m_invInertiasOut;
};

}  // namespace hknpSolverVelocity_Implementation

inline void hknpSolverVelocity::init() {
    vector0()->setZero();
    vector1()->setZero();
}

template <class VECTOR>
inline void hknpSolverVelocity::getLinearVelocities(const hknpSolverVelocity *velocities, VECTOR &linVelsOut) {
    linVelsOut.template gather<sizeof(hknpSolverVelocity)>(velocities->linearVelocity());
}

template <class VECTOR>
inline void hknpSolverSumVelocity::getLinearVelocities(const hknpSolverSumVelocity *velocities, VECTOR &linVelsOut) {
    linVelsOut.template gather<sizeof(hknpSolverSumVelocity)>(velocities->linearVelocity());
}

template <class VECTOR>
inline void hknpSolverVelocity::getAngularVelocities(const hknpSolverVelocity *velocities, VECTOR &angVelsOut) {
    hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, VECTOR> action(velocities, angVelsOut);
    hkMxUnroller<0, sizeof(VECTOR) / sizeof(hkVector4f), 1>::step(action);
}

template <class VECTOR>
inline void hknpSolverSumVelocity::getAngularVelocities(const hknpSolverSumVelocity *velocities, VECTOR &angVelsOut) {
    hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, VECTOR> action(velocities, angVelsOut);
    hkMxUnroller<0, sizeof(VECTOR) / sizeof(hkVector4f), 1>::step(action);
}

inline hkVector4f *hknpSolverVelocity::linearVelocity() {
    return reinterpret_cast<hkVector4f *>(this);
}

inline const hkVector4f *hknpSolverVelocity::linearVelocity() const {
    return reinterpret_cast<const hkVector4f *>(this);
}

inline const float *hknpSolverVelocity::angularVelocity() const {
    return m_angularVelocity;
}

inline float *hknpSolverVelocity::angularVelocity() {
    return m_angularVelocity;
}

inline hkVector4f *hknpSolverVelocity::vector0() {
    return reinterpret_cast<hkVector4f *>(this);
}

inline hkVector4f *hknpSolverVelocity::vector1() {
    return reinterpret_cast<hkVector4f *>(this) + 1;
}

inline const hkVector4f *hknpSolverVelocity::vector0() const {
    return reinterpret_cast<const hkVector4f *>(this);
}

inline const hkVector4f *hknpSolverVelocity::vector1() const {
    return reinterpret_cast<const hkVector4f *>(this) + 1;
}

inline hkVector4f *hknpSolverSumVelocity::linearVelocity() {
    return reinterpret_cast<hkVector4f *>(this);
}

inline const hkVector4f *hknpSolverSumVelocity::linearVelocity() const {
    return reinterpret_cast<const hkVector4f *>(this);
}

inline const float *hknpSolverSumVelocity::angularVelocity() const {
    return m_angularVelocity;
}

inline hkVector4f *hknpSolverSumVelocity::vector0() {
    return reinterpret_cast<hkVector4f *>(this);
}

inline hkVector4f *hknpSolverSumVelocity::vector1() {
    return reinterpret_cast<hkVector4f *>(this) + 1;
}

inline const hkVector4f *hknpSolverSumVelocity::vector0() const {
    return reinterpret_cast<const hkVector4f *>(this);
}

inline const hkVector4f *hknpSolverSumVelocity::vector1() const {
    return reinterpret_cast<const hkVector4f *>(this) + 1;
}

template <class VECTOR>
inline void hknpSolverVelocity::getAll(const hknpSolverVelocity **const velocities, VECTOR &linVelsOut, VECTOR &angVelsOut, VECTOR &invInertiasOut) {
    hknpSolverVelocity_Implementation::GetAllAction2<hknpSolverVelocity, VECTOR> action(velocities, linVelsOut, angVelsOut, invInertiasOut);
    hkMxUnroller<0, sizeof(VECTOR) / sizeof(hkVector4f), 1>::step(action);
}

template <class VECTOR>
inline void hknpSolverVelocity::setVelocities(const VECTOR &linVels, const VECTOR &angVels, hknpSolverVelocity **velocitiesOut) {
    hknpSolverVelocity_Implementation::SetVelocitiesAction2<hknpSolverVelocity, VECTOR> action(velocitiesOut, linVels, angVels);
    hkMxUnroller<0, sizeof(VECTOR) / sizeof(hkVector4f), 1>::step(action);
}

inline void hknpSolverVelocity::setInvInertias(const hkHalf *h) {
    m_invInertiaTensor[0] = h[0];
    m_invInertiaTensor[1] = h[1];
    m_invInertiaTensor[2] = h[2];
    m_invMassIntertia = h[3];
}

// They are the upper halves of the floats in the second vector.
inline void hknpSolverVelocity::getInvInertias(hkVector4f &inertias) const {
    hkIntVector zero;
    zero.setZero();
    hkIntVector v;
    v.setCombineTail16To32(*reinterpret_cast<const hkIntVector *>(vector1()), zero);
    v.storeAsFloat32BitRepresentation(inertias);
}

inline void hknpSolverSumVelocity::init() {
    vector0()->setZero();
    vector1()->setZero();
}

inline void hknpSolverVelocity::getLinearVelocity(hkVector4f &velOut) const {
    velOut = *linearVelocity();
}

inline void hknpSolverSumVelocity::getLinearVelocity(hkVector4f &velOut) const {
    velOut = *linearVelocity();
}

inline void hknpSolverVelocity::setVelocity(const hkVector4f &linVel, const hkVector4f &angVel) {
    hkVector4f angVelYZXX;
    angVelYZXX.setPermutation<hkVectorPermutation::YZXX>(angVel);
    vector0()->setXYZ_W(linVel, angVelYZXX);
    angVelYZXX.store<2, HK_IO_SIMD_ALIGNED>(m_angularVelocity + 1);
}

inline void hknpSolverSumVelocity::setVelocity(const hkVector4f &linVel, const hkVector4f &angVel) {
    *linearVelocity() = linVel;
    setAngularVelocity(angVel);
}

inline void hknpSolverVelocity::getAngularVelocity(hkVector4f &velOut) const {
    velOut.load<4, HK_IO_NATIVE_ALIGNED>(angularVelocity());
    velOut.zeroComponent<3>();
}

inline void hknpSolverVelocity::getAngularVelocityUndefinedW(hkVector4f &velOut) const {
    velOut.load<4, HK_IO_NATIVE_ALIGNED>(angularVelocity());
}

inline void hknpSolverSumVelocity::getAngularVelocity(hkVector4f &velOut) const {
    velOut.load<4, HK_IO_NATIVE_ALIGNED>(angularVelocity());
    velOut.zeroComponent<3>();
}

inline void hknpSolverSumVelocity::getAngularVelocityUndefinedW(hkVector4f &velOut) const {
    velOut.load<4, HK_IO_NATIVE_ALIGNED>(angularVelocity());
}

inline void hknpSolverSumVelocity::setAngularVelocity(const hkVector4f &v) {
    v.store<3, HK_IO_NATIVE_ALIGNED>(angularVelocity());
}

template <class VECTOR>
inline void hknpSolverSumVelocity::getVelocities(const hknpSolverSumVelocity **const velocities, VECTOR &linVelsOut, VECTOR &angVelsOut) {
    hknpSolverVelocity_Implementation::GetVelocitiesAction2<hknpSolverSumVelocity, VECTOR> action(velocities, linVelsOut, angVelsOut);
    hkMxUnroller<0, sizeof(VECTOR) / sizeof(hkVector4f), 1>::step(action);
}

inline void hknpSolverSumVelocity::setAngularSpeedLimit(const hkSimdFloat32 &value) {
    value.store<1>(&m_angularSpeedLimit);
}

inline void hknpSolverSumVelocity::setOriginalMotionId(hknpMotionId value) {
    m_originalMotionId = value;
}

inline void hknpSolverSumVelocity::setMotionPropertiesId(hknpMotionPropertiesId value) {
    m_motionPropertiesId = value;
}
