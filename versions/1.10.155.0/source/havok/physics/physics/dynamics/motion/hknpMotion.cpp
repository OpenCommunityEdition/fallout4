#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"

void hknpMotion::setPreviousStepVelocities(const hkVector4f &linearVelocity, const hkVector4f &angularVelocity,
    const hkVector4f &centerOfLinearVelocityInWorld) {
    hkVector4f ang;
    ang._setRotatedInverseDir(m_orientation, angularVelocity);
    m_previousStepAngularVelocity = ang;
    hkVector4f diff;
    diff.setSub(centerOfLinearVelocityInWorld, *reinterpret_cast<const hkSimdFloat32 *>(this));
    hkVector4f lin;
    lin.setCross(diff, angularVelocity);
    lin.add(linearVelocity);
    m_previousStepLinearVelocity = lin;
}

void hknpMotion::setAngularVelocity(const hkVector4f &angVelocity) {
    m_angularVelocity._setRotatedInverseDir(m_orientation, angVelocity);
}

void hknpMotion::checkConsistency() const {}
