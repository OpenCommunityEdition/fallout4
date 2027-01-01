#include "havok/cloth/setup/constraint/bendstiffness/hclbendstiffnesssetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclBendStiffnessSetupObject::~hclBendStiffnessSetupObject() {
}

hclConstraintSetType hclBendStiffnessSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_BEND_STIFFNESS;
}
