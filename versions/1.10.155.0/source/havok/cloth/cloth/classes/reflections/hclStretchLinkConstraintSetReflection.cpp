#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclStretchLinkConstraintSetClass;
extern hkClass hclStretchLinkConstraintSetLinkClass;

const hkClass &hclStretchLinkConstraintSet::Link::staticClass() {
    return hclStretchLinkConstraintSetLinkClass;
}

const hkClass &hclStretchLinkConstraintSet::staticClass() {
    return hclStretchLinkConstraintSetClass;
}
