#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wheelfriction/hkpwheelfrictionconstraintdata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpWheelFrictionConstraintData::init(hkpWheelFrictionConstraintAtom::Axle *apAxle, float afValue) {
    m_atoms.m_friction.m_radius = afValue;
    m_atoms.m_friction.m_axle = apAxle;
    m_atoms.m_friction.m_forwardAxis = 1;
    m_atoms.m_friction.m_sideAxis = 2;
    m_atoms.m_friction.m_maxFrictionForce = 3.40282e+38f;
    m_atoms.m_friction.m_isEnabled = 1;
}

hkBool hkpWheelFrictionConstraintData::isValid() const {
    return hkBool(m_atoms.m_friction.m_axle != 0);
}

int hkpWheelFrictionConstraintData::getType() const {
    return 20;
}

void hkpWheelFrictionConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 192, arConstraintInfo);
}

void hkpWheelFrictionConstraintData::setMaxFrictionForce(float afValue) {
    m_atoms.m_friction.m_maxFrictionForce = afValue;
}

void hkpWheelFrictionConstraintData::setTorque(float afValue) {
    m_atoms.m_friction.m_torque = afValue;
}

float hkpWheelFrictionConstraintData::getSpinVelocity() {
    return m_atoms.m_friction.m_axle->m_spinVelocity;
}

void hkpWheelFrictionConstraintData::setSpinVelocity(float afValue) {
    m_atoms.m_friction.m_axle->m_spinVelocity = afValue;
}

void hkpWheelFrictionConstraintData::setInvInertia(float afValue) {
    hkpWheelFrictionConstraintAtom::Axle *pM_axle = m_atoms.m_friction.m_axle;
    pM_axle->m_invInertia = afValue;
    if (afValue == 0.0f)
        pM_axle->m_inertia = 0.0f;
    else
        pM_axle->m_inertia = 1.0f / afValue;
}

void hkpWheelFrictionConstraintData::setImpulseScaling(float afValue, float afValue2) {
    hkpWheelFrictionConstraintAtom::Axle *pM_axle = m_atoms.m_friction.m_axle;
    pM_axle->m_impulseScaling = afValue;
    pM_axle->m_impulseMax = afValue2;
}

float hkpWheelFrictionConstraintData::getForwardFrictionImpulse() {
    return m_atoms.m_friction.m_frictionImpulse[0];
}

float hkpWheelFrictionConstraintData::getSideFrictionImpulse() {
    return m_atoms.m_friction.m_frictionImpulse[1];
}

float hkpWheelFrictionConstraintData::getForwardSlipImpulse() {
    return m_atoms.m_friction.m_slipImpulse[0];
}

float hkpWheelFrictionConstraintData::getSideSlipImpulse() {
    return m_atoms.m_friction.m_slipImpulse[1];
}

void hkpWheelFrictionConstraintData::resetSolverData() {
    m_atoms.m_friction.m_frictionImpulse[0] = 0.0f;
    m_atoms.m_friction.m_frictionImpulse[1] = 0.0f;
    m_atoms.m_friction.m_slipImpulse[0] = 0.0f;
    m_atoms.m_friction.m_slipImpulse[1] = 0.0f;
}
