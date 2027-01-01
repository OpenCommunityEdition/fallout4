#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/compressed/hknpcompressedheightfieldshape.h"

extern hkClass hknpCompressedHeightFieldShapeClass;

const hkClass &hknpCompressedHeightFieldShape::staticClass() {
    return hknpCompressedHeightFieldShapeClass;
}
