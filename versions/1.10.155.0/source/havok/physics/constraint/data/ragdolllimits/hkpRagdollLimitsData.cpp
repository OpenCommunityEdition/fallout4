#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"

void hkpRagdollLimitsData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_rotations, 208, arConstraintInfo);
}

void hkpRagdollLimitsData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 3;
    arRuntimeInfo.m_sizeOfExternalRuntime = 28;
}

int hkpRagdollLimitsData::getType() const {
    return 19;
}
