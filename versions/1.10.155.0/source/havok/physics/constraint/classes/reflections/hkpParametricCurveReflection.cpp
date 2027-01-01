#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/pointtopath/hkpparametriccurve.h"

extern const hkClass hkpParametricCurveClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hkpParametricCurveClass(
    "hkpParametricCurve",
    &hkReferencedObjectClass,
    sizeof(hkpParametricCurve),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpParametricCurve::staticClass() {
    return hkpParametricCurveClass;
}
