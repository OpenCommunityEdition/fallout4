#include "havok/cloth/cloth/collide/shape/plane/hclplaneshape.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclPlaneShapeClass;

const hkClass &hclPlaneShape::staticClass() {
    return hclPlaneShapeClass;
}
