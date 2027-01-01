#include "havok/cloth/cloth/collide/shape/sphere/hclsphereshape.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclSphereShapeClass;

const hkClass &hclSphereShape::staticClass() {
    return hclSphereShapeClass;
}
