#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclStretchLinkConstraintSetMxClass;
extern hkClass hclStretchLinkConstraintSetMxBatchClass;
extern hkClass hclStretchLinkConstraintSetMxSingleClass;

const hkClass &hclStretchLinkConstraintSetMx::Batch::staticClass() {
    return hclStretchLinkConstraintSetMxBatchClass;
}

const hkClass &hclStretchLinkConstraintSetMx::Single::staticClass() {
    return hclStretchLinkConstraintSetMxSingleClass;
}

const hkClass &hclStretchLinkConstraintSetMx::staticClass() {
    return hclStretchLinkConstraintSetMxClass;
}
