#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"

extern hkClass hknpShapeInstanceClass;

const hkClass &hknpShapeInstance::staticClass() {
    return hknpShapeInstanceClass;
}
