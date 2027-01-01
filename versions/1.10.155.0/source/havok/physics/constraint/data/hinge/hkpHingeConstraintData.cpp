#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hinge/hkphingeconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

hkpHingeConstraintData::hkpHingeConstraintData() {
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = 0;
}

void hkpHingeConstraintData::setBreachImpulse(float afValue) {
    m_atoms.m_ballSocket.m_breachImpulse = afValue;
}

float hkpHingeConstraintData::getBreachImpulse() const {
    return m_atoms.m_ballSocket.m_breachImpulse;
}

void hkpHingeConstraintData::setBodyToNotify(int aiValue) {
    m_atoms.m_ballSocket.m_bodiesToNotify = 1 << aiValue;
}

unsigned char hkpHingeConstraintData::getNotifiedBodyIndex() const {
    return m_atoms.m_ballSocket.m_bodiesToNotify >> 1;
}

void hkpHingeConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 192, arConstraintInfo);
}

int hkpHingeConstraintData::getType() const {
    return 1;
}
