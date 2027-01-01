#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData() {
    m_atoms.m_pivots.m_translationA.setZero();
    m_atoms.m_pivots.m_translationB.setZero();
}

void hkpBallAndSocketConstraintData::setInBodySpace(const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {
    m_atoms.m_pivots.m_translationA = arVector4f;
    m_atoms.m_pivots.m_translationB = arVector4f2;
}

void hkpBallAndSocketConstraintData::setBreachImpulse(float afValue) {
    m_atoms.m_ballSocket.m_breachImpulse = afValue;
}

float hkpBallAndSocketConstraintData::getBreachImpulse() const {
    return m_atoms.m_ballSocket.m_breachImpulse;
}

void hkpBallAndSocketConstraintData::setMaximumLinearImpulse(float afValue) {
    m_atoms.m_setupStabilization.m_maxLinImpulse = afValue;
    m_atoms.m_ballSocket.m_enableLinearImpulseLimit = afValue < 3.40282e+38f;
}

float hkpBallAndSocketConstraintData::getMaximumLinearImpulse() const {
    return m_atoms.m_setupStabilization.m_maxLinImpulse;
}

void hkpBallAndSocketConstraintData::setBodyToNotify(int aiValue) {
    m_atoms.m_ballSocket.m_bodiesToNotify = 1 << aiValue;
}

unsigned char hkpBallAndSocketConstraintData::getNotifiedBodyIndex() const {
    return m_atoms.m_ballSocket.m_bodiesToNotify >> 1;
}

void hkpBallAndSocketConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_pivots, 80, arConstraintInfo);
}

int hkpBallAndSocketConstraintData::getType() const {
    return 0;
}
