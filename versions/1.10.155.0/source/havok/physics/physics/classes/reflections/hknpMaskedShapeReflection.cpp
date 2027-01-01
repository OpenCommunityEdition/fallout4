#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"

extern hkClass hknpMaskedShapeClass;
extern hkClass hknpMaskedShapeMaskWrapperClass;

const hkClass &hknpMaskedShape::MaskWrapper::staticClass() {
    return hknpMaskedShapeMaskWrapperClass;
}

const hkClass &hknpMaskedShape::staticClass() {
    return hknpMaskedShapeClass;
}
