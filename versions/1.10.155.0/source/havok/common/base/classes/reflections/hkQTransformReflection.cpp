#include "havok/common/base/math/qtransform/hkqtransform.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkQTransformClass;

const hkClass &hkQTransform::staticClass() {
    return hkQTransformClass;
}
