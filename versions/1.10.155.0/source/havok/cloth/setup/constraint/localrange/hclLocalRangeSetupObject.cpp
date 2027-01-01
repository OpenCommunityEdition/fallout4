#include "havok/cloth/setup/constraint/localrange/hcllocalrangesetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclLocalRangeSetupObject::~hclLocalRangeSetupObject() {
}

hclConstraintSetType hclLocalRangeSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_LOCAL_RANGE;
}
