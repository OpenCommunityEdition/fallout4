#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"

namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4f &, hkMatrix4f &, const hkSimdFloat32 &); }

hkResult hkMatrix4f::setInverse(const hkMatrix4f &arMatrix4f, const hkSimdFloat32 &arSimdFloat32) {
    return __hkMatrix4UtilAlgo::setInverse(arMatrix4f, *this, arSimdFloat32);
}

void hkMatrix4f::sub(const hkMatrix4f &a) {
    m_col0.sub(a.m_col0);
    m_col1.sub(a.m_col1);
    m_col2.sub(a.m_col2);
    m_col3.sub(a.m_col3);
}
