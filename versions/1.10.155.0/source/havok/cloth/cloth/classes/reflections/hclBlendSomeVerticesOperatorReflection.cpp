#include "havok/cloth/cloth/operator/blend/hclblendsomeverticesoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclBlendSomeVerticesOperatorClass;
extern hkClass hclBlendSomeVerticesOperatorBlendEntryClass;

const hkClass &hclBlendSomeVerticesOperator::BlendEntry::staticClass() {
    return hclBlendSomeVerticesOperatorBlendEntryClass;
}

const hkClass &hclBlendSomeVerticesOperator::staticClass() {
    return hclBlendSomeVerticesOperatorClass;
}
