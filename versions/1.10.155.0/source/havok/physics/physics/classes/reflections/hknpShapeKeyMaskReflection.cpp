#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"

extern hkClass hknpShapeKeyMaskClass;

const hkClass &hknpShapeKeyMask::staticClass() {
    return hknpShapeKeyMaskClass;
}
