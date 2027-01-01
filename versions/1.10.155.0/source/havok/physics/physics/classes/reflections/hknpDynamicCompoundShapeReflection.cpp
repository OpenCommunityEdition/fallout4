#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"

extern const hkClass hknpDynamicCompoundShapeClass;

const hkClass &hknpDynamicCompoundShape::staticClass() {
    return hknpDynamicCompoundShapeClass;
}
