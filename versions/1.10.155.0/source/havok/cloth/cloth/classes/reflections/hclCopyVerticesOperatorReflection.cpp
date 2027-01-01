#include "havok/cloth/cloth/operator/vertexcopy/hclcopyverticesoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclCopyVerticesOperatorClass;

const hkClass &hclCopyVerticesOperator::staticClass() {
    return hclCopyVerticesOperatorClass;
}
