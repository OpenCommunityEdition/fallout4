#include "havok/cloth/cloth/collide/shape/taperedcapsule/hcltaperedcapsuleshape.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclTaperedCapsuleShapeClass;

const hkClass &hclTaperedCapsuleShape::staticClass() {
    return hclTaperedCapsuleShapeClass;
}
