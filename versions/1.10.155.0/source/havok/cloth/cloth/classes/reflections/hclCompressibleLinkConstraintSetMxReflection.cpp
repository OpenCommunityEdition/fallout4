#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintsetmx.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclCompressibleLinkConstraintSetMxClass;
extern hkClass hclCompressibleLinkConstraintSetMxBatchClass;
extern hkClass hclCompressibleLinkConstraintSetMxSingleClass;

const hkClass &hclCompressibleLinkConstraintSetMx::Batch::staticClass() {
    return hclCompressibleLinkConstraintSetMxBatchClass;
}

const hkClass &hclCompressibleLinkConstraintSetMx::Single::staticClass() {
    return hclCompressibleLinkConstraintSetMxSingleClass;
}

const hkClass &hclCompressibleLinkConstraintSetMx::staticClass() {
    return hclCompressibleLinkConstraintSetMxClass;
}
