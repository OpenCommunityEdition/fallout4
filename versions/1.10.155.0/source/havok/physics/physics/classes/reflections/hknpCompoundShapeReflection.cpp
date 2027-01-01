#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"

extern hkClass hknpCompoundShapeClass;
extern hkClass hknpCompoundShapeKeyMaskClass;

const hkClass &hknpCompoundShape::staticClass() {
    return hknpCompoundShapeClass;
}

const hkClass &hknpCompoundShapeKeyMask::staticClass() {
    return hknpCompoundShapeKeyMaskClass;
}
