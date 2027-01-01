#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

void hkQuaternionf::setFromEulerAngles_Approximate(const hkSimdFloat32 &arSimdFloat32, const hkSimdFloat32 &arSimdFloat322,
                                                   const hkSimdFloat32 &arSimdFloat323) {
    setFromEulerAngles(arSimdFloat32, arSimdFloat322, arSimdFloat323);
}
