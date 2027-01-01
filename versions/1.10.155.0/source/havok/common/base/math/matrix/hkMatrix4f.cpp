#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hkbasetypes.h"

namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4f &, hkMatrix4f &, const hkSimdFloat32 &); }

hkResult hkMatrix4f::setInverse(const hkMatrix4f &arMatrix4f, const hkSimdFloat32 &arSimdFloat32) {
    return __hkMatrix4UtilAlgo::setInverse(arMatrix4f, *this, arSimdFloat32);
}
