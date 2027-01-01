#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

extern hkClass hknpCollisionDispatchTypeClass;
extern hkClass hknpShapeTypeClass;

const hkClass &hknpCollisionDispatchType::staticClass() {
    return hknpCollisionDispatchTypeClass;
}

const hkClass &hknpShapeType::staticClass() {
    return hknpShapeTypeClass;
}
