#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/physics2012/dynamics/constraint/breakable/hkpbreakableconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryout.h"
#include "havok/source/physics2012/dynamics/constraint/breakable/hkpbreakableconstraintdata.h"

hkpBreakableConstraintData::~hkpBreakableConstraintData() {
}

void hkpBreakableConstraintData::buildNopJacobian(const hkpConstraintQueryIn &arConstraintQueryIn,
                                                  hkpConstraintQueryOut &arConstraintQueryOut) {
    arConstraintQueryIn.m_beginConstraints(arConstraintQueryIn, arConstraintQueryOut, 0, 8);
}

void hkpBreakableConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = m_childNumSolverResults;
    arRuntimeInfo.m_sizeOfExternalRuntime = m_childRuntimeSize + 52;
}

int hkpBreakableConstraintData::getType() const {
    return 12;
}

void hkpBreakableConstraintData::SetWrappedConstraintData(hkpConstraintData *apConstraintData) {
    if (apConstraintData)
        apConstraintData->addReference();
    if (m_constraintData)
        m_constraintData->removeReference();
    m_constraintData = apConstraintData;
}
