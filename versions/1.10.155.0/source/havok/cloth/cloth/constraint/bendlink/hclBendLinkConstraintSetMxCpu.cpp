#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx() : hclConstraintSet(HCL_CONSTRAINTSET_BEND_LINK_MX) {}

hkBool hclBendLinkConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBendLinkConstraintSetMx::spuElfsSupported() const {
    return 1;
}
