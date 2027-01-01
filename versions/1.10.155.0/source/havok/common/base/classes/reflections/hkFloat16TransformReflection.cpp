#include "havok/common/base/math/float16transform/hkfloat16transform.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkFloat16TransformClass;

const hkClass &hkFloat16Transform::staticClass() {
    return hkFloat16TransformClass;
}
