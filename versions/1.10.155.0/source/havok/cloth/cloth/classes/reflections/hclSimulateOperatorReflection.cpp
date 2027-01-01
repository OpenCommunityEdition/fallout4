#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/operator/simulate/hclsimulateoperator.h"

extern hkClass hclSimulateOperatorClass;

const hkClass &hclSimulateOperator::staticClass() {
    return hclSimulateOperatorClass;
}
