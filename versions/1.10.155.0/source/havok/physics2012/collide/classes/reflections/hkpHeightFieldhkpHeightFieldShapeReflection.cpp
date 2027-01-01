#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics2012/collide/shape/heightfield/hkpheightfieldshape.h"

extern const hkClass hkpHeightFieldShapeClass;
extern const hkClass hkpShapeClass;

const hkClass hkpHeightFieldShapeClass(
    "hkpHeightFieldShape",
    &hkpShapeClass,
    sizeof(hkpHeightFieldShape),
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

const hkClass &hkpHeightFieldShape::staticClass() {
    return hkpHeightFieldShapeClass;
}
