#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryout.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

namespace hkString { void memSet(void *, int, int); }

hkpConstraintData::hkpConstraintData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag) {}

void hkpConstraintData::addInstance(hkpConstraintRuntime *apConstraintRuntime, int aiValue) const {
    if (apConstraintRuntime)
        hkString::memSet(apConstraintRuntime, 0, aiValue);
}

hkpSolverResults *hkpConstraintData::getSolverResults(hkpConstraintRuntime *apConstraintRuntime) const {
    return reinterpret_cast<hkpSolverResults *>(apConstraintRuntime);
}

void hkpConstraintData::setMaximumLinearImpulse(float afValue) {}

void hkpConstraintData::setMaximumAngularImpulse(float afValue) {}

void hkpConstraintData::setBreachImpulse(float afValue) {}

float hkpConstraintData::getMaximumLinearImpulse() const {
    return 3.40282e+38f;
}

float hkpConstraintData::getMaximumAngularImpulse() const {
    return 3.40282e+38f;
}

float hkpConstraintData::getBreachImpulse() const {
    return 3.40282e+38f;
}

unsigned char hkpConstraintData::getNotifiedBodyIndex() const {
    return 255;
}

void hkpConstraintData::setBodyToNotify(int aiValue) {}

void hkpConstraintData::setSolvingMethod(hkpConstraintAtom::SolvingMethod aeSolvingMethod) {}

hkResult hkpConstraintData::setInertiaStabilizationFactor(float afValue) {
    return hkResult(HK_FAILURE);
}

hkResult hkpConstraintData::getInertiaStabilizationFactor(float &arValue) const {
    return hkResult(HK_FAILURE);
}

void hkpConstraintData::buildJacobian(const hkpConstraintQueryIn &arConstraintQueryIn, hkpConstraintQueryOut &arConstraintQueryOut) {}

void hkpConstraintData::buildJacobianCallback(const hkpConstraintQueryIn &arConstraintQueryIn,
                                              const hkpConstraintQueryOut &arConstraintQueryOut) {}
