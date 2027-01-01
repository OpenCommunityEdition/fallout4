#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"

extern hkClass hclConstraintSetClass;

const hkClass &hclConstraintSet::staticClass() {
    return hclConstraintSetClass;
}
