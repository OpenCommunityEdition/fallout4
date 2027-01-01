#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

namespace hkSweptTransformUtil { void setCentreOfRotationLocal(const hkVector4f &, hkMotionState &); }
namespace hkSweptTransformUtil { void warpToPosition(const hkVector4f &, hkMotionState &); }
namespace hkSweptTransformUtil { void warpToRotation(const hkQuaternionf &, hkMotionState &); }
namespace hkSweptTransformUtil { void warpTo(const hkVector4f &, const hkQuaternionf &, hkMotionState &); }
namespace hkSweptTransformUtil { void warpTo(const hkTransformf &, hkMotionState &); }

void hkpMotion::setMassInv(float afValue) {
    m_inertiaAndMassInv.m_quad.m128_f32[3] = afValue;
}

void hkpMotion::setCenterOfMassInLocal(const hkVector4f &arVector4f) {
    hkSweptTransformUtil::setCentreOfRotationLocal(arVector4f, m_motionState);
}

void hkpMotion::setPosition(const hkVector4f &arVector4f) {
    hkSweptTransformUtil::warpToPosition(arVector4f, m_motionState);
}

void hkpMotion::setRotation(const hkQuaternionf &arQuaternionf) {
    hkSweptTransformUtil::warpToRotation(arQuaternionf, m_motionState);
}

void hkpMotion::setPositionAndRotation(const hkVector4f &arVector4f, const hkQuaternionf &arQuaternionf) {
    hkSweptTransformUtil::warpTo(arVector4f, arQuaternionf, m_motionState);
}

void hkpMotion::setTransform(const hkTransformf &arTransformf) {
    hkSweptTransformUtil::warpTo(arTransformf, m_motionState);
}

void hkpMotion::setLinearVelocity(const hkVector4f &arVector4f) {
    m_linearVelocity = arVector4f;
}

void hkpMotion::setAngularVelocity(const hkVector4f &arVector4f) {
    m_angularVelocity = arVector4f;
}

void hkpMotion::getMotionStateAndVelocitiesAndDeactivationType(hkpMotion *apMotion) {
    apMotion->m_motionState = m_motionState;
    apMotion->m_linearVelocity = m_linearVelocity;
    apMotion->m_angularVelocity = m_angularVelocity;
    apMotion->m_deactivationIntegrateCounter = m_deactivationIntegrateCounter;
}

void hkpMotion::setDeactivationClass(int aiValue) {
    m_motionState.m_deactivationClass = static_cast<unsigned char>(aiValue);
}
