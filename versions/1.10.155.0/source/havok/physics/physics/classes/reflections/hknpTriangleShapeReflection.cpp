#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"

extern hkClass hknpTriangleShapeClass;

const hkClass &hknpTriangleShape::staticClass() {
    return hknpTriangleShapeClass;
}
