#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx() : hclConstraintSet(HCL_CONSTRAINTSET_STRETCH_LINK_MX) {}

hkBool hclStretchLinkConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStretchLinkConstraintSetMx::spuElfsSupported() const {
    return 1;
}
