#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx() :
    hclConstraintSet(HCL_CONSTRAINTSET_STANDARD_LINK_MX) {
}

hkBool hclStandardLinkConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStandardLinkConstraintSetMx::spuElfsSupported() const {
    return 1;
}
