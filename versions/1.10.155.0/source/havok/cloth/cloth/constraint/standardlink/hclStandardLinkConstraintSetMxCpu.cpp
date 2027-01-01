#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx() : hclConstraintSet(HCL_CONSTRAINTSET_STANDARD_LINK_MX) {}

hkBool hclStandardLinkConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclStandardLinkConstraintSetMx::spuElfsSupported() const {
    return 1;
}
