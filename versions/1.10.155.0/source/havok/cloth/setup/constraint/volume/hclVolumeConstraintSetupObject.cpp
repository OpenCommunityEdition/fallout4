#include "havok/cloth/setup/constraint/volume/hclvolumeconstraintsetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclVolumeConstraintSetupObject::~hclVolumeConstraintSetupObject() {
}

hclConstraintSetType hclVolumeConstraintSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_VOLUME;
}
