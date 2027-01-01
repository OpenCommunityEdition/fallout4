#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclStandardLinkConstraintSet::hclStandardLinkConstraintSet() :
    hclConstraintSet(HCL_CONSTRAINTSET_STANDARD_LINK) {
}

hkBool hclStandardLinkConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStandardLinkConstraintSet::spuElfsSupported() const {
    return 1;
}
