#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraintmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclVolumeConstraintMx::hclVolumeConstraintMx() :
    hclConstraintSet(HCL_CONSTRAINTSET_VOLUME_MX) {
}

hkBool hclVolumeConstraintMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclVolumeConstraintMx::spuElfsSupported() const {
    return 1;
}
