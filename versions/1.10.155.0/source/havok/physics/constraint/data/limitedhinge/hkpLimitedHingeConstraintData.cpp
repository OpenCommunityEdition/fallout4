#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

hkpLimitedHingeConstraintData::~hkpLimitedHingeConstraintData() {
    if (m_atoms.m_angMotor.m_motor)
        m_atoms.m_angMotor.m_motor->removeReference();
}

void hkpLimitedHingeConstraintData::setBreachImpulse(float afValue) {
    m_atoms.m_ballSocket.m_breachImpulse = afValue;
}

float hkpLimitedHingeConstraintData::getBreachImpulse() const {
    return m_atoms.m_ballSocket.m_breachImpulse;
}

void hkpLimitedHingeConstraintData::setBodyToNotify(int aiValue) {
    m_atoms.m_ballSocket.m_bodiesToNotify = 1 << aiValue;
}

unsigned char hkpLimitedHingeConstraintData::getNotifiedBodyIndex() const {
    return m_atoms.m_ballSocket.m_bodiesToNotify >> 1;
}

void hkpLimitedHingeConstraintData::setMotor(hkpConstraintMotor *apConstraintMotor) {
    if (apConstraintMotor)
        apConstraintMotor->addReference();
    if (m_atoms.m_angMotor.m_motor)
        m_atoms.m_angMotor.m_motor->removeReference();
    m_atoms.m_angMotor.m_motor = apConstraintMotor;
}

void hkpLimitedHingeConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 264, arConstraintInfo);
}

void hkpLimitedHingeConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 10;
    arRuntimeInfo.m_sizeOfExternalRuntime = 96;
}

int hkpLimitedHingeConstraintData::getType() const {
    return 2;
}
