#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/physics2012/dynamics/constraint/constraintkit/hkpgenericconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/constraintkit/hkpgenericconstraintscheme.h"

void hkpGenericConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    int iNumSolverResults = m_scheme.m_info.m_numSolverResults;
    arRuntimeInfo.m_numSolverResults = iNumSolverResults;
    arRuntimeInfo.m_sizeOfExternalRuntime = iNumSolverResults * 8;
}

hkVector4f *hkpGenericConstraintData::getParameters(int aiValue) {
    return &m_scheme.m_data[aiValue];
}

hkpGenericConstraintDataScheme *hkpGenericConstraintData::getScheme() {
    return &m_scheme;
}

hkBool hkpGenericConstraintData::isValid() const {
    return hkBool(true);
}

int hkpGenericConstraintData::getType() const {
    return 10;
}
