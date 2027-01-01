#include "havok/cloth/setup/constraint/transition/hcltransitionsetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclTransitionSetupObject::~hclTransitionSetupObject() {
}

hclConstraintSetType hclTransitionSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_TRANSITION;
}
