#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrixfnm.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvectornf.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkMatrixfNm::hkMatrixfNm(const hkMatrixfNm &rhs) {
    *this = rhs;
}

void hkMatrixfNm::setSize(int aiValue, int aiValue2) {
    if (aiValue2 != m_numCols || aiValue != m_numRows)
        _setSize(aiValue, aiValue2);
}

hkMatrixfNm::hkMatrixfNm(int numRows, int numCols, const float *values) : m_numCols(numCols) {
    m_numRows = numRows;
    bool bResult = numRows > 0 && numCols > 0;
    if (bResult) {
        int numEle = (numRows + 3 >> 2) * numCols;
        m_elements.setSize(numEle);
        _setValues(numRows, numCols, values, const_cast<hkVector4f *>(m_elements.begin()));
    }
}

void hkMatrixfNm::add(const hkMatrixfNm &a) {
    const hkVector4f *dst = m_elements.begin();
    const hkVector4f *end = &m_elements.begin()[m_elements.getSize()];
    const hkVector4f *src = a.m_elements.begin();
    for (; dst != end; dst++, src++)
        const_cast<hkVector4f *>(dst)->add(*src);
}

void hkMatrixfNm::sub(const hkMatrixfNm &a) {
    const hkVector4f *dst = m_elements.begin();
    const hkVector4f *end = &m_elements.begin()[m_elements.getSize()];
    const hkVector4f *src = a.m_elements.begin();
    for (; dst != end; dst++, src++)
        const_cast<hkVector4f *>(dst)->sub(*src);
}

void hkMatrixfNm::getColumnAlias(int aiValue, hkVectorNf &arVectorNf) {
    arVectorNf.alias(&m_elements[(m_numRows + 3 >> 2) * aiValue], m_numRows);
}

void hkMatrixfNm::setFpuMul(const hkMatrixfNm &a, const hkMatrixfNm &b) {
    setSize(a.m_numRows, b.m_numCols);
    for (int c = 0; c < b.m_numCols; ++c) {
        for (int iValue = 0; iValue < a.m_numRows; ++iValue) {
            float sum = 0.0f;
            for (int i = 0; i < b.m_numRows; ++i)
                sum += a(iValue, i) * b(i, c);
            (*this)(iValue, c) = sum;
        }
    }
}
