#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/convex/capsule/hknpcapsuleshape.h"

extern hkClass hknpCapsuleShapeClass;

const hkClass &hknpCapsuleShape::staticClass() {
    return hknpCapsuleShapeClass;
}
