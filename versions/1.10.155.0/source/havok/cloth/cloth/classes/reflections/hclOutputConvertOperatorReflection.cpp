#include "havok/cloth/cloth/operator/convert/hcloutputconvertoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclOutputConvertOperatorClass;

const hkClass &hclOutputConvertOperator::staticClass() {
    return hclOutputConvertOperatorClass;
}
