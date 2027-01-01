#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hksimddouble64.h"

void hkQuaterniond::setFromEulerAngles_Approximate(const hkSimdDouble64 &arSimdDouble64, const hkSimdDouble64 &arSimdDouble642,
                                                   const hkSimdDouble64 &arSimdDouble643) {
    setFromEulerAngles(arSimdDouble64, arSimdDouble642, arSimdDouble643);
}
