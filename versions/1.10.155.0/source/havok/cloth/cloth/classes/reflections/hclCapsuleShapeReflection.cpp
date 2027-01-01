#include "havok/cloth/cloth/collide/shape/capsule/hclcapsuleshape.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclCapsuleShapeClass;

const hkClass &hclCapsuleShape::staticClass() {
    return hclCapsuleShapeClass;
}
