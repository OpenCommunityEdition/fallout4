#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpsimplecontactconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

hkpSolverResults *hkpSimpleContactConstraintData::getSolverResults(hkpConstraintRuntime *apConstraintRuntime) const {
    return 0;
}

hkBool hkpSimpleContactConstraintData::isValid() const {
    return hkBool(true);
}

int hkpSimpleContactConstraintData::getType() const {
    return 11;
}
