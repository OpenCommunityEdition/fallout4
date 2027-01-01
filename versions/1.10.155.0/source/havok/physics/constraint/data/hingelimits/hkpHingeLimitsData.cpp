#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hingelimits/hkphingelimitsdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpHingeLimitsData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_rotations, 144, arConstraintInfo);
}

void hkpHingeLimitsData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 3;
    arRuntimeInfo.m_sizeOfExternalRuntime = 28;
}

int hkpHingeLimitsData::getType() const {
    return 18;
}
