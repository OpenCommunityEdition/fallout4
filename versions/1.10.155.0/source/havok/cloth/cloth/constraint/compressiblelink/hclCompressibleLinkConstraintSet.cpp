#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_COMPRESSIBLE_LINK) {}

hkBool hclCompressibleLinkConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclCompressibleLinkConstraintSet::spuElfsSupported() const {
    return 1;
}
