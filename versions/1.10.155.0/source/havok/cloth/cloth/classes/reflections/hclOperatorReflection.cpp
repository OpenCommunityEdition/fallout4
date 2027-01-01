#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"

extern hkClass hclOperatorClass;

const hkClass &hclOperator::staticClass() {
    return hclOperatorClass;
}
