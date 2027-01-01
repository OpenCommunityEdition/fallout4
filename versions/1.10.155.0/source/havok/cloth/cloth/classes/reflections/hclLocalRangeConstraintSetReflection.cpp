#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclLocalRangeConstraintSetClass;
extern hkClass hclLocalRangeConstraintSetLocalConstraintClass;

const hkClass &hclLocalRangeConstraintSet::LocalConstraint::staticClass() {
    return hclLocalRangeConstraintSetLocalConstraintClass;
}

const hkClass &hclLocalRangeConstraintSet::staticClass() {
    return hclLocalRangeConstraintSetClass;
}
