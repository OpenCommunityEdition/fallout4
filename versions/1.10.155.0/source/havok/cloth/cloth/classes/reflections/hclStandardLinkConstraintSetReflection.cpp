#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclStandardLinkConstraintSetClass;
extern hkClass hclStandardLinkConstraintSetLinkClass;

const hkClass &hclStandardLinkConstraintSet::Link::staticClass() {
    return hclStandardLinkConstraintSetLinkClass;
}

const hkClass &hclStandardLinkConstraintSet::staticClass() {
    return hclStandardLinkConstraintSetClass;
}
