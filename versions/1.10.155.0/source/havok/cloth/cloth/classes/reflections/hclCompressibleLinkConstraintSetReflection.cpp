#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclCompressibleLinkConstraintSetClass;
extern hkClass hclCompressibleLinkConstraintSetLinkClass;

const hkClass &hclCompressibleLinkConstraintSet::Link::staticClass() {
    return hclCompressibleLinkConstraintSetLinkClass;
}

const hkClass &hclCompressibleLinkConstraintSet::staticClass() {
    return hclCompressibleLinkConstraintSetClass;
}
