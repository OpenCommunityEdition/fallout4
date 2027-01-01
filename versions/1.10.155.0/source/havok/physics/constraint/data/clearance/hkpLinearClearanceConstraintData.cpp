#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/clearance/hkplinearclearanceconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

void hkpLinearClearanceConstraintData::setInBodySpace(hkpLinearClearanceConstraintData::Type type, const hkVector4f &pivotA,
    const hkVector4f &pivotB, const hkVector4f &axis1A, const hkVector4f &axis1B, const hkVector4f &axis2A, const hkVector4f &axis2B) {
    m_atoms.m_transforms.m_transformA.getTranslation() = pivotA;
    m_atoms.m_transforms.m_transformB.getTranslation() = pivotB;
    m_atoms.m_transforms.m_transformA.getColumn(0) = axis1A;
    m_atoms.m_transforms.m_transformA.getColumn(0).normalize3();
    m_atoms.m_transforms.m_transformA.getColumn(1) = axis2A;
    m_atoms.m_transforms.m_transformA.getColumn(1).normalize3();
    m_atoms.m_transforms.m_transformA.getColumn(2).setCross(m_atoms.m_transforms.m_transformA.getColumn(0),
        m_atoms.m_transforms.m_transformA.getColumn(1));
    m_atoms.m_transforms.m_transformB.getColumn(0) = axis1B;
    m_atoms.m_transforms.m_transformB.getColumn(0).normalize3();
    m_atoms.m_transforms.m_transformB.getColumn(1) = axis2B;
    m_atoms.m_transforms.m_transformB.getColumn(1).normalize3();
    m_atoms.m_transforms.m_transformB.getColumn(2).setCross(m_atoms.m_transforms.m_transformB.getColumn(0),
        m_atoms.m_transforms.m_transformB.getColumn(1));
    signed char axisIndex[3] = {3, 2, 0};
    m_atoms.m_ang.m_numConstrainedAxes = axisIndex[type];
}

void hkpLinearClearanceConstraintData::setMotor(hkpConstraintMotor *apConstraintMotor) {
    if (apConstraintMotor)
        apConstraintMotor->addReference();
    if (m_atoms.m_motor.m_motor)
        m_atoms.m_motor.m_motor->removeReference();
    m_atoms.m_motor.m_motor = apConstraintMotor;
}

void hkpLinearClearanceConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 280, arConstraintInfo);
}

void hkpLinearClearanceConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 14;
    arRuntimeInfo.m_sizeOfExternalRuntime = 120;
}

int hkpLinearClearanceConstraintData::getType() const {
    return 25;
}
