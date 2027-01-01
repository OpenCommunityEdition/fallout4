#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclStretchLinkConstraintSet::hclStretchLinkConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_STRETCH_LINK) {}

hkBool hclStretchLinkConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStretchLinkConstraintSet::spuElfsSupported() const {
    return 1;
}
