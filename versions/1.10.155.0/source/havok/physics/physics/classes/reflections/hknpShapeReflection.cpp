#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

extern hkClass hknpShapeClass;
extern hkClass hknpShapeMassPropertiesClass;

const hkClass &hknpShape::staticClass() {
    return hknpShapeClass;
}

const hkClass &hknpShapeMassProperties::staticClass() {
    return hknpShapeMassPropertiesClass;
}
