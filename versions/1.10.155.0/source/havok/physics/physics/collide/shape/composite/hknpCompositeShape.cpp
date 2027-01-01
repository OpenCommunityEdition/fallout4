#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"

extern hkClass hknpCompositeShapeClass;

const hkClass *hknpCompositeShape::getClassType() const {
    return &hknpCompositeShapeClass;
}
