#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/pointtoplane/hkppointtoplaneconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpPointToPlaneConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 160, arConstraintInfo);
}

void hkpPointToPlaneConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo &infoOut) const {
    if (wantRuntime) {
        infoOut.m_numSolverResults = 1;
        infoOut.m_sizeOfExternalRuntime = 8;
    } else {
        infoOut.m_sizeOfExternalRuntime = 0;
        infoOut.m_numSolverResults = 0;
    }
}

int hkpPointToPlaneConstraintData::getType() const {
    return 14;
}
