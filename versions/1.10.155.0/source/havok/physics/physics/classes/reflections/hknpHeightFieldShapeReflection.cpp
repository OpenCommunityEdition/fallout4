#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"

extern hkClass hknpHeightFieldShapeClass;

const hkClass &hknpHeightFieldShape::staticClass() {
    return hknpHeightFieldShapeClass;
}
