#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx() :
    hclConstraintSet(HCL_CONSTRAINTSET_STRETCH_LINK_MX) {
}

hkBool hclStretchLinkConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStretchLinkConstraintSetMx::spuElfsSupported() const {
    return 1;
}
