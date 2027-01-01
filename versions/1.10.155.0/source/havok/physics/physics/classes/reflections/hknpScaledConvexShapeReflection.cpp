#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"

extern hkClass hknpScaledConvexShapeBaseClass;
extern hkClass hknpScaledConvexShapeClass;

const hkClass &hknpScaledConvexShape::staticClass() {
    return hknpScaledConvexShapeClass;
}

const hkClass &hknpScaledConvexShapeBase::staticClass() {
    return hknpScaledConvexShapeBaseClass;
}
