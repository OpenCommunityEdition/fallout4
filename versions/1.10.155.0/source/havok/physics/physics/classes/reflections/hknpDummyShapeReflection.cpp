#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/dummy/hknpdummyshape.h"

extern hkClass hknpDummyShapeClass;

const hkClass &hknpDummyShape::staticClass() {
    return hknpDummyShapeClass;
}
