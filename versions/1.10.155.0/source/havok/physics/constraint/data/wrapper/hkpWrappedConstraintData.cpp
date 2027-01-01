#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

hkpWrappedConstraintData::hkpWrappedConstraintData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                   hkpConstraintData(aFinishLoadedObjectFlag), m_constraintData(aFinishLoadedObjectFlag) {}

void hkpWrappedConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    m_constraintData->getConstraintInfo(arConstraintInfo);
}

hkBool hkpWrappedConstraintData::isValid() const {
    return m_constraintData->isValid();
}

void hkpWrappedConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    m_constraintData->getRuntimeInfo(aBool, arRuntimeInfo);
}

hkpSolverResults *hkpWrappedConstraintData::getSolverResults(hkpConstraintRuntime *apConstraintRuntime) const {
    return m_constraintData->getSolverResults(apConstraintRuntime);
}

const hkpConstraintData *hkpWrappedConstraintData::getWrappedConstraintData() const {
    return m_constraintData;
}

hkpConstraintData *hkpWrappedConstraintData::accessWrappedConstraintData() {
    return m_constraintData;
}
