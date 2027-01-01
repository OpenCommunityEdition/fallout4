#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx() : hclConstraintSet(HCL_CONSTRAINTSET_BEND_STIFFNESS_MX) {}

hkBool hclBendStiffnessConstraintSetMx::spuSupported(const hclSimClothInstance *apHclSimClothInstance) const {
    return hkBool(true);
}

unsigned int hclBendStiffnessConstraintSetMx::spuElfsSupported() const {
    return 1;
}
