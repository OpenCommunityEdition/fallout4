#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"

void hkMatrix3f::changeBasis(const hkRotationf &arRotationf) {
    hkMatrix3f kMatrix3f;
    kMatrix3f.setMulInverse(*this, arRotationf);
    setMul(arRotationf, kMatrix3f);
}
