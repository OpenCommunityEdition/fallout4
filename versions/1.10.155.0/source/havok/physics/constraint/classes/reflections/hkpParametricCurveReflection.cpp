#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h"

extern hkClass hkpParametricCurveClass;

const hkClass &hkpParametricCurve::staticClass() {
    return hkpParametricCurveClass;
}
