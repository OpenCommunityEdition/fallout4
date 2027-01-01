#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/fixed/hkpfixedconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpFixedConstraintData::setMaximumLinearImpulse(float afValue) {
    m_atoms.m_setupStabilization.m_maxLinImpulse = afValue;
    m_atoms.m_ballSocket.m_enableLinearImpulseLimit = afValue < 3.40282e+38f;
}

void hkpFixedConstraintData::setMaximumAngularImpulse(float afValue) {
    m_atoms.m_setupStabilization.m_maxAngImpulse = afValue;
}

float hkpFixedConstraintData::getMaximumLinearImpulse() const {
    return m_atoms.m_setupStabilization.m_maxLinImpulse;
}

float hkpFixedConstraintData::getMaximumAngularImpulse() const {
    return m_atoms.m_setupStabilization.m_maxAngImpulse;
}

void hkpFixedConstraintData::setBodyToNotify(int aiValue) {
    m_atoms.m_ballSocket.m_bodiesToNotify = 1 << aiValue;
}

unsigned char hkpFixedConstraintData::getNotifiedBodyIndex() const {
    return m_atoms.m_ballSocket.m_bodiesToNotify >> 1;
}

void hkpFixedConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 192, arConstraintInfo);
}

int hkpFixedConstraintData::getType() const {
    return 23;
}
