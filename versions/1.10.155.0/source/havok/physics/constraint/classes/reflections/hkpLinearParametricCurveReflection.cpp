#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h"

extern hkClass hkpLinearParametricCurveClass;

const hkClass &hkpLinearParametricCurve::staticClass() {
    return hkpLinearParametricCurveClass;
}
