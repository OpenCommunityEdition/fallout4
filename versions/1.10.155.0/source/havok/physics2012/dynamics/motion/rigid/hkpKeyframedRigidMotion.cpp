#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpkeyframedrigidmotion.h"

void hkpKeyframedRigidMotion::setMass(float afValue) {}

void hkpKeyframedRigidMotion::setMass(const hkSimdFloat32 &arSimdFloat32) {}

void hkpKeyframedRigidMotion::setMassInv(float afValue) {}

void hkpKeyframedRigidMotion::setMassInv(const hkSimdFloat32 &arSimdFloat32) {}

void hkpKeyframedRigidMotion::setInertiaLocal(const hkMatrix3f &arMatrix3f) {}

void hkpKeyframedRigidMotion::setInertiaInvLocal(const hkMatrix3f &arMatrix3f) {}

void hkpKeyframedRigidMotion::applyLinearImpulse(const hkVector4f &arVector4f) {}

void hkpKeyframedRigidMotion::applyPointImpulse(const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {}

void hkpKeyframedRigidMotion::applyAngularImpulse(const hkVector4f &arVector4f) {}

void hkpKeyframedRigidMotion::applyForce(float afValue, const hkVector4f &arVector4f) {}

void hkpKeyframedRigidMotion::applyForce(float afValue, const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {}

void hkpKeyframedRigidMotion::applyTorque(float afValue, const hkVector4f &arVector4f) {}

void hkpKeyframedRigidMotion::setStepPosition(float afValue, float afValue2) {}

void hkpKeyframedRigidMotion::setStoredMotion(hkpMaxSizeMotion *apMaxSizeMotion) {
    if (apMaxSizeMotion)
        apMaxSizeMotion->addReference();
    if (m_savedMotion)
        m_savedMotion->removeReference();
    m_savedMotion = apMaxSizeMotion;
}
