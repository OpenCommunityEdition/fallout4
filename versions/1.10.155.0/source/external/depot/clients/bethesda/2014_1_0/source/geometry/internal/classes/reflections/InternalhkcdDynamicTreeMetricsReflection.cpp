#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"

extern hkClass hkcdDynamicTreeCentroidMetricClass;
extern hkClass hkcdDynamicTreeBalanceMetricClass;
extern hkClass hkcdDynamicTreeAnisotropicMetricClass;

namespace hkcdDynamicTree {

const hkClass &AnisotropicMetric::staticClass() {
    return hkcdDynamicTreeAnisotropicMetricClass;
}

const hkClass &BalanceMetric::staticClass() {
    return hkcdDynamicTreeBalanceMetricClass;
}

const hkClass &CentroidMetric::staticClass() {
    return hkcdDynamicTreeCentroidMetricClass;
}

}  // namespace hkcdDynamicTree
