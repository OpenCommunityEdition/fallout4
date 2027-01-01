#include "havok/common/base/math/matrix/hkmatrixfnm.h"
#include "havok/common/base/math/vector/hkvectornf.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkMatrixfNm::setSize(int aiValue, int aiValue2) {
    if (aiValue2 != m_numCols || aiValue != m_numRows)
        _setSize(aiValue, aiValue2);
}

void hkMatrixfNm::getColumnAlias(int aiValue, hkVectorNf &arVectorNf) {
    arVectorNf.alias(&m_elements[(m_numRows + 3 >> 2) * aiValue], m_numRows);
}
