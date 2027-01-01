#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/collide/shape/hknpshapekeymask.h"

extern const hkClass hknpShapeKeyMaskClass;
extern const hkClass hkBaseObjectClass;

const hkClass hknpShapeKeyMaskClass(
    "hknpShapeKeyMask",
    &hkBaseObjectClass,
    sizeof(hknpShapeKeyMask),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpShapeKeyMask::staticClass() {
    return hknpShapeKeyMaskClass;
}
