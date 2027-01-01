#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

int hkpRackAndPinionConstraintData::getType() const {
    return 21;
}

void hkpRackAndPinionConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 160, arConstraintInfo);
}

void hkpRackAndPinionConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 1;
    arRuntimeInfo.m_sizeOfExternalRuntime = 20;
}
