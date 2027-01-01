#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"

extern hkClass hknpSphereShapeClass;

const hkClass &hknpSphereShape::staticClass() {
    return hknpSphereShapeClass;
}
