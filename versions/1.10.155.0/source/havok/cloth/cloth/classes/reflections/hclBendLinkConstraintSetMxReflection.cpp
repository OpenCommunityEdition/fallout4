#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclBendLinkConstraintSetMxClass;
extern hkClass hclBendLinkConstraintSetMxBatchClass;
extern hkClass hclBendLinkConstraintSetMxSingleClass;

const hkClass &hclBendLinkConstraintSetMx::Batch::staticClass() {
    return hclBendLinkConstraintSetMxBatchClass;
}

const hkClass &hclBendLinkConstraintSetMx::Single::staticClass() {
    return hclBendLinkConstraintSetMxSingleClass;
}

const hkClass &hclBendLinkConstraintSetMx::staticClass() {
    return hclBendLinkConstraintSetMxClass;
}
