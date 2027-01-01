#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclVolumeConstraint::hclVolumeConstraint() : hclConstraintSet(HCL_CONSTRAINTSET_VOLUME) {}

unsigned int hclVolumeConstraint::spuElfsSupported() const {
    return 1;
}
