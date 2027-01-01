#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclBendStiffnessConstraintSetMxClass;
extern hkClass hclBendStiffnessConstraintSetMxBatchClass;
extern hkClass hclBendStiffnessConstraintSetMxSingleClass;

const hkClass &hclBendStiffnessConstraintSetMx::Batch::staticClass() {
    return hclBendStiffnessConstraintSetMxBatchClass;
}

const hkClass &hclBendStiffnessConstraintSetMx::Single::staticClass() {
    return hclBendStiffnessConstraintSetMxSingleClass;
}

const hkClass &hclBendStiffnessConstraintSetMx::staticClass() {
    return hclBendStiffnessConstraintSetMxClass;
}
