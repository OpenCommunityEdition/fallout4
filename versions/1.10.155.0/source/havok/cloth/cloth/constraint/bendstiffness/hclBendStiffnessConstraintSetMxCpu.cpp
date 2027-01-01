#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"

hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx() :
    hclConstraintSet(HCL_CONSTRAINTSET_BEND_STIFFNESS_MX) {
}

hkBool hclBendStiffnessConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBendStiffnessConstraintSetMx::spuElfsSupported() const {
    return 1;
}
