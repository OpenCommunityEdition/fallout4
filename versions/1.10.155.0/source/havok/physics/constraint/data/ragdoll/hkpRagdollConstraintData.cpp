#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

void hkpRagdollConstraintData::setBreachImpulse(float afValue) {
    m_atoms.m_ballSocket.m_breachImpulse = afValue;
}

float hkpRagdollConstraintData::getBreachImpulse() const {
    return m_atoms.m_ballSocket.m_breachImpulse;
}

void hkpRagdollConstraintData::setBodyToNotify(int aiValue) {
    m_atoms.m_ballSocket.m_bodiesToNotify = 1 << aiValue;
}

unsigned char hkpRagdollConstraintData::getNotifiedBodyIndex() const {
    return m_atoms.m_ballSocket.m_bodiesToNotify >> 1;
}

void hkpRagdollConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 384, arConstraintInfo);
}

void hkpRagdollConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 18;
    arRuntimeInfo.m_sizeOfExternalRuntime = 176;
}

void hkpRagdollConstraintData::setMaxFrictionTorque(float afValue) {
    m_atoms.m_angFriction.m_maxFrictionTorque = afValue;
}

hkBool hkpRagdollConstraintData::isValid() const {
    if (!m_atoms.m_ballSocket.m_solvingMethod.val() && !m_atoms.m_setupStabilization.m_enabled)
        return hkBool(false);
    return hkBool(m_atoms.m_transforms.m_transformA.getRotation().isOrthonormal(1e-05f)
        && m_atoms.m_transforms.m_transformB.getRotation().isOrthonormal(1e-05f) && m_atoms.m_coneLimit.m_minAngle == -100.0f
        && m_atoms.m_coneLimit.m_maxAngle >= 0.0f && m_atoms.m_coneLimit.m_maxAngle <= 3.1415927f
        && m_atoms.m_planesLimit.m_minAngle <= m_atoms.m_planesLimit.m_maxAngle
        && m_atoms.m_twistLimit.m_minAngle <= m_atoms.m_twistLimit.m_maxAngle);
}

hkpRagdollConstraintData::~hkpRagdollConstraintData() {
    for (int i = 0; i < 3; ++i) {
        if (m_atoms.m_ragdollMotors.m_motors[i])
            m_atoms.m_ragdollMotors.m_motors[i]->removeReference();
    }
}

void hkpRagdollConstraintData::setTarget(const hkMatrix3f &arMatrix3f) {
    m_atoms.m_ragdollMotors.m_target_bRca.setMul(m_atoms.m_transforms.m_transformB.getRotation(), arMatrix3f);
}

void hkpRagdollConstraintData::setTargetRelativeOrientationOfBodies(const hkRotationf &arRotationf) {
    m_atoms.m_ragdollMotors.m_target_bRca.setMul(arRotationf, m_atoms.m_transforms.m_transformA.getRotation());
}

void hkpRagdollConstraintData::getTarget(hkMatrix3f &arMatrix3f) {
    arMatrix3f.setMulInverseMul(m_atoms.m_transforms.m_transformB.getRotation(), m_atoms.m_ragdollMotors.m_target_bRca);
}

hkpConstraintMotor *hkpRagdollConstraintData::getTwistMotor() const {
    return m_atoms.m_ragdollMotors.m_motors[0];
}

void hkpRagdollConstraintData::setMotor(hkpRagdollConstraintData::MotorIndex aeMotorIndex, hkpConstraintMotor *apConstraintMotor) {
    if (apConstraintMotor)
        apConstraintMotor->addReference();
    if (m_atoms.m_ragdollMotors.m_motors[aeMotorIndex])
        m_atoms.m_ragdollMotors.m_motors[aeMotorIndex]->removeReference();
    m_atoms.m_ragdollMotors.m_motors[aeMotorIndex] = apConstraintMotor;
}

void hkpRagdollConstraintData::setTwistMotor(hkpConstraintMotor *apConstraintMotor) {
    setMotor(MOTOR_TWIST, apConstraintMotor);
}

hkpConstraintMotor *hkpRagdollConstraintData::getConeMotor() const {
    return m_atoms.m_ragdollMotors.m_motors[2];
}

void hkpRagdollConstraintData::setConeMotor(hkpConstraintMotor *apConstraintMotor) {
    setMotor(MOTOR_CONE, apConstraintMotor);
}

hkpConstraintMotor *hkpRagdollConstraintData::getPlaneMotor() const {
    return m_atoms.m_ragdollMotors.m_motors[1];
}

void hkpRagdollConstraintData::setPlaneMotor(hkpConstraintMotor *apConstraintMotor) {
    setMotor(MOTOR_PLANE, apConstraintMotor);
}

int hkpRagdollConstraintData::getType() const {
    return 7;
}
