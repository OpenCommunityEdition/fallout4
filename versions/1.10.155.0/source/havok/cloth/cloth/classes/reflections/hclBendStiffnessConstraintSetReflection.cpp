#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclBendStiffnessConstraintSetClass;
extern hkClass hclBendStiffnessConstraintSetLinkClass;

const hkClass &hclBendStiffnessConstraintSet::Link::staticClass() {
    return hclBendStiffnessConstraintSetLinkClass;
}

const hkClass &hclBendStiffnessConstraintSet::staticClass() {
    return hclBendStiffnessConstraintSetClass;
}
