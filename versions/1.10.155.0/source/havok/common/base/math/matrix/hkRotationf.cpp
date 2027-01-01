#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

void hkRotationf::setAxisAngle(const hkVector4f &arVector4f, float afValue) {
    hkQuaternionf kQuaternionf;
    kQuaternionf.setAxisAngle(arVector4f, afValue);
    set(kQuaternionf);
}

void hkRotationf::setAxisAngle(const hkVector4f &arVector4f, const hkSimdFloat32 &arSimdFloat32) {
    hkQuaternionf kQuaternionf;
    kQuaternionf.setAxisAngle(arVector4f, arSimdFloat32);
    set(kQuaternionf);
}

bool hkRotationf::isOk() const {
    return isOrthonormal(1.1e-05f) && hkMatrix3f::isOk();
}
