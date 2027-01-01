#include "havok/cloth/cloth/collide/shape/convexplanes/hclconvexplanesshape.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclConvexPlanesShapeClass;

const hkClass &hclConvexPlanesShape::staticClass() {
    return hclConvexPlanesShapeClass;
}
