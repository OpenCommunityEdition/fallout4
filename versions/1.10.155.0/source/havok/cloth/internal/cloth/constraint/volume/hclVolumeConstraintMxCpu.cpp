#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraintmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclVolumeConstraintMx::hclVolumeConstraintMx() : hclConstraintSet(HCL_CONSTRAINTSET_VOLUME_MX) {}

hkBool hclVolumeConstraintMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclVolumeConstraintMx::spuElfsSupported() const {
    return 1;
}
