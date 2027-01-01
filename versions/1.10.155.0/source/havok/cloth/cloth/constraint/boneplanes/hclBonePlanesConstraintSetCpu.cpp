#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBonePlanesConstraintSet::hclBonePlanesConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_BONE_PLANES) {}

hclBonePlanesConstraintSet::~hclBonePlanesConstraintSet() {}

hkBool hclBonePlanesConstraintSet::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBonePlanesConstraintSet::spuElfsSupported() const {
    return 1;
}
