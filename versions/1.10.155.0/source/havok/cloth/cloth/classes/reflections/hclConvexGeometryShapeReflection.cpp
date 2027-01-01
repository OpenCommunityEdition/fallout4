#include "havok/cloth/cloth/collide/shape/convexgeometry/hclconvexgeometryshape.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclConvexGeometryShapeClass;

const hkClass &hclConvexGeometryShape::staticClass() {
    return hclConvexGeometryShapeClass;
}
