#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclStandardLinkConstraintSetMxClass;
extern hkClass hclStandardLinkConstraintSetMxBatchClass;
extern hkClass hclStandardLinkConstraintSetMxSingleClass;

const hkClass &hclStandardLinkConstraintSetMx::Batch::staticClass() {
    return hclStandardLinkConstraintSetMxBatchClass;
}

const hkClass &hclStandardLinkConstraintSetMx::Single::staticClass() {
    return hclStandardLinkConstraintSetMxSingleClass;
}

const hkClass &hclStandardLinkConstraintSetMx::staticClass() {
    return hclStandardLinkConstraintSetMxClass;
}
