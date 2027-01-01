#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet() :
    hclConstraintSet(HCL_CONSTRAINTSET_COMPRESSIBLE_LINK) {
}

hkBool hclCompressibleLinkConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclCompressibleLinkConstraintSet::spuElfsSupported() const {
    return 1;
}
