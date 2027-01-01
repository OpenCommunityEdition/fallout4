#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclBendLinkConstraintSetClass;
extern hkClass hclBendLinkConstraintSetLinkClass;

const hkClass &hclBendLinkConstraintSet::Link::staticClass() {
    return hclBendLinkConstraintSetLinkClass;
}

const hkClass &hclBendLinkConstraintSet::staticClass() {
    return hclBendLinkConstraintSetClass;
}
