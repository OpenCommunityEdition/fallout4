#pragma once

inline int hknpMxJacobianSorter::MxJacobianElement::checkAndReserveEntry(unsigned int bodyIdsHashCode, hknpMxContactJacobianBase<1> **jacOut, hknpMxContactJacobianBase<1> **__restrict jacOnPpuOut) {
    if (m_usedBodiesHashCode & bodyIdsHashCode) {
        return -1;
    }
    const int index = m_numJacUsed;
    m_usedBodiesHashCode |= bodyIdsHashCode;
    m_numJacUsed = index + 1;
    *jacOut = m_jacs;
    *jacOnPpuOut = *jacOut;
    return index;
}

inline hknpMxJacobianSorter::hknpMxJacobianSorter(hknpCsContactJacWriter *__restrict jacWriter) {
    init(jacWriter);
}

inline void hknpMxJacobianSorter::init(hknpCsContactJacWriter *__restrict jacWriter) {
    m_jacWriter = jacWriter;
    m_searchOffset = 0;
    m_numOpenElements = 0;
}
