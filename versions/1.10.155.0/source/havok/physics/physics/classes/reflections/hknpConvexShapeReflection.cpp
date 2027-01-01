#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"

extern hkClass hknpConvexShapeClass;

const hkClass &hknpConvexShape::staticClass() {
    return hknpConvexShapeClass;
}
