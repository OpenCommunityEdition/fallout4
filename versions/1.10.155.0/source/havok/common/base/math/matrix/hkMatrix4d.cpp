#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/types/hkbasetypes.h"

namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4d &, hkMatrix4d &, const hkSimdDouble64 &); }

hkResult hkMatrix4d::setInverse(const hkMatrix4d &arMatrix4d, const hkSimdDouble64 &arSimdDouble64) {
    return __hkMatrix4UtilAlgo::setInverse(arMatrix4d, *this, arSimdDouble64);
}

void hkMatrix4d::add(const hkMatrix4d &a) {
    m_col0.add(a.m_col0);
    m_col1.add(a.m_col1);
    m_col2.add(a.m_col2);
    m_col3.add(a.m_col3);
}

void hkMatrix4d::sub(const hkMatrix4d &a) {
    m_col0.sub(a.m_col0);
    m_col1.sub(a.m_col1);
    m_col2.sub(a.m_col2);
    m_col3.sub(a.m_col3);
}
