#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"

hclVolumeConstraint::hclVolumeConstraint() :
    hclConstraintSet(HCL_CONSTRAINTSET_VOLUME) {
}

unsigned int hclVolumeConstraint::spuElfsSupported() const {
    return 1;
}
