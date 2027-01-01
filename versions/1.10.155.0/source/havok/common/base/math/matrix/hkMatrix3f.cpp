#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

void hkMatrix3f::changeBasis(const hkRotationf &arRotationf) {
    hkMatrix3f kMatrix3f;
    kMatrix3f.setMulInverse(*this, arRotationf);
    setMul(arRotationf, kMatrix3f);
}

void hkMatrix3f::mul(const hkMatrix3f &a) {
    hkMatrix3f kMatrix3f;
    kMatrix3f.setMul(*this, a);
    m_col0.m_quad = kMatrix3f.m_col0.m_quad;
    m_col1.m_quad = kMatrix3f.m_col1.m_quad;
    m_col2.m_quad = kMatrix3f.m_col2.m_quad;
}
