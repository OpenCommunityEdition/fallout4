#pragma once

__forceinline hkBool hkMatrixfNm::isSquare() const {
    return m_numCols > 0 && m_numCols == m_numRows;
}

__forceinline void hkMatrixfNm::operator=(const hkMatrixfNm &m) {
    m_numCols = m.m_numCols;
    m_numRows = m.m_numRows;
    m_elements = m.m_elements;
}

__forceinline int hkMatrixfNm::getNumRows() const {
    return m_numRows;
}

__forceinline int hkMatrixfNm::getNumColumns() const {
    return m_numCols;
}

__forceinline int hkMatrixfNm::getVectorStride() const {
    return (m_numRows + 3) >> 2;
}

__forceinline int hkMatrixfNm::getRealStride() const {
    return (m_numRows + 3) & ~3;
}

__forceinline const float * hkMatrixfNm::getRealElements() const {
    return reinterpret_cast<const float *>(m_elements.begin());
}

__forceinline float * hkMatrixfNm::getRealElements() {
    return reinterpret_cast<float *>(m_elements.begin());
}

__forceinline const float & hkMatrixfNm::operator()(int row, int column) const {
    return getRealElements()[row + column * getVectorStride() * 4];
}

__forceinline float & hkMatrixfNm::operator()(int row, int column) {
    return getRealElements()[row + column * getVectorStride() * 4];
}

__forceinline const hkVector4f * hkMatrixfNm::getVectors() const {
    return m_elements.begin();
}

__forceinline hkVector4f * hkMatrixfNm::getVectors() {
    return m_elements.begin();
}

__forceinline hkMatrixfNm::hkMatrixfNm() : m_numRows(0), m_numCols(0) {
}

__forceinline hkMatrixfNm::hkMatrixfNm(int numRows, int numColumns) {
    _setSize(numRows, numColumns);
}
