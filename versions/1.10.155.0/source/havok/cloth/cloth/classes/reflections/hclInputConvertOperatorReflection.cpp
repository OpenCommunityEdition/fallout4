#include "havok/cloth/cloth/operator/convert/hclinputconvertoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclInputConvertOperatorClass;

const hkClass &hclInputConvertOperator::staticClass() {
    return hclInputConvertOperatorClass;
}
