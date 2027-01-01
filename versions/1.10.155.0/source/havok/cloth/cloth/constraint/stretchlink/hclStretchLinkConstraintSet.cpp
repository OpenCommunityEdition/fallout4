#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclStretchLinkConstraintSet::hclStretchLinkConstraintSet() :
    hclConstraintSet(HCL_CONSTRAINTSET_STRETCH_LINK) {
}

hkBool hclStretchLinkConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStretchLinkConstraintSet::spuElfsSupported() const {
    return 1;
}
