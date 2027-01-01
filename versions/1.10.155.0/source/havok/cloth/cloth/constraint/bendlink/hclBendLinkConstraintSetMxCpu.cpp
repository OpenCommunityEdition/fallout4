#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx() :
    hclConstraintSet(HCL_CONSTRAINTSET_BEND_LINK_MX) {
}

hkBool hclBendLinkConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBendLinkConstraintSetMx::spuElfsSupported() const {
    return 1;
}
