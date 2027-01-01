#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclStandardLinkConstraintSet::hclStandardLinkConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_STANDARD_LINK) {}

hkBool hclStandardLinkConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStandardLinkConstraintSet::spuElfsSupported() const {
    return 1;
}
