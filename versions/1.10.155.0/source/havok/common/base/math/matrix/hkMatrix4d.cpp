#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/types/hkbasetypes.h"

namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4d &, hkMatrix4d &, const hkSimdDouble64 &); }

hkResult hkMatrix4d::setInverse(const hkMatrix4d &arMatrix4d, const hkSimdDouble64 &arSimdDouble64) {
    return __hkMatrix4UtilAlgo::setInverse(arMatrix4d, *this, arSimdDouble64);
}
