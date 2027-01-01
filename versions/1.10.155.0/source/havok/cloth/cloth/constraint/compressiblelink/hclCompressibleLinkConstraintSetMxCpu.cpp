#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx() : hclConstraintSet(HCL_CONSTRAINTSET_COMPRESSIBLE_LINK_MX) {}

hkBool hclCompressibleLinkConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclCompressibleLinkConstraintSetMx::spuElfsSupported() const {
    return 1;
}
