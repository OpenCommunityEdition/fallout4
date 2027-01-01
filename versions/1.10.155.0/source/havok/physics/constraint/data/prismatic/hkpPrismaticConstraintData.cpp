#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

void hkpPrismaticConstraintData::setMotor(hkpConstraintMotor *apConstraintMotor) {
    if (apConstraintMotor)
        apConstraintMotor->addReference();
    if (m_atoms.m_motor.m_motor)
        m_atoms.m_motor.m_motor->removeReference();
    m_atoms.m_motor.m_motor = apConstraintMotor;
}

void hkpPrismaticConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 248, arConstraintInfo);
}

void hkpPrismaticConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 10;
    arRuntimeInfo.m_sizeOfExternalRuntime = 88;
}

int hkpPrismaticConstraintData::getType() const {
    return 6;
}
