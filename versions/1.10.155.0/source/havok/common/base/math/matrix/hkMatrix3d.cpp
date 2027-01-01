#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/vector/hksimddouble64.h"

void hkMatrix3d::changeBasis(const hkRotationd &second) {
    hkMatrix3d state;
    state.setMulInverse(*this, second);
    setMul(second, state);
}

void hkMatrix3d::mul(const hkMatrix3d &a) {
    hkMatrix3d kMatrix3d;
    kMatrix3d.setMul(*this, a);
    *this = kMatrix3d;
}

hkSimdDouble64 hkMatrix3d::frobeniusNormSqr() const {
    return m_col1.lengthSquared3() + m_col0.lengthSquared3() + m_col2.lengthSquared3();
}
