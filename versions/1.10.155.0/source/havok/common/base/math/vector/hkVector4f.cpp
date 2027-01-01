#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

void hkVector4f::setTransformedInversePos(const hkQTransformf &a, const hkVector4f &b) {
    _setTransformedInversePos(a, b);
}
