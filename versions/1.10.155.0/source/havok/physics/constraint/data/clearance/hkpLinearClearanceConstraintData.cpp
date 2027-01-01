#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/clearance/hkplinearclearanceconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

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
