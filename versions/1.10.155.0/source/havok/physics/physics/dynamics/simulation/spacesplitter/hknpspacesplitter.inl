#pragma once
#include "havok/common/base/math/vector/hkintvector.h"

inline int hknpSpaceSplitter::getCellIdx(const hkVector4f &pos) const {
    int res = 0;
    switch (m_type.val()) {
        case TYPE_SINGLE:
            static_cast<const hknpSingleCellSpaceSplitter *>(this)->getCellIdxImpl(pos, &res);
            break;
        case TYPE_DYNAMIC:
            static_cast<const hknpDynamicSpaceSplitter *>(this)->getCellIdxImpl(pos, &res);
            break;
        case TYPE_GRID:
            static_cast<const hknpGridSpaceSplitter *>(this)->getCellIdxImpl(pos, &res);
            break;
    }
    return res;
}

inline void hknpSpaceSplitter::applyThreadData(const hknpSpaceSplitterData *threadData, int numThreadData, const hkIntSpaceUtil *intSpaceUtil) {
    switch (m_type.val()) {
        case TYPE_SINGLE:
            static_cast<hknpSingleCellSpaceSplitter *>(this)->applyThreadDataImpl(threadData, numThreadData, intSpaceUtil);
            break;
        case TYPE_DYNAMIC:
            static_cast<hknpDynamicSpaceSplitter *>(this)->applyThreadDataImpl(threadData, numThreadData, intSpaceUtil);
            break;
        case TYPE_GRID:
            static_cast<hknpGridSpaceSplitter *>(this)->applyThreadDataImpl(threadData, numThreadData, intSpaceUtil);
            break;
    }
}

inline void hknpSpaceSplitter::islandActivated(int numBodies, const hkAabb &aabb) {
    switch (m_type.val()) {
        case TYPE_SINGLE:
            static_cast<hknpSingleCellSpaceSplitter *>(this)->islandActivatedImpl(numBodies, aabb);
            break;
        case TYPE_DYNAMIC:
            static_cast<hknpDynamicSpaceSplitter *>(this)->islandActivatedImpl(numBodies, aabb);
            break;
        case TYPE_GRID:
            static_cast<hknpGridSpaceSplitter *>(this)->islandActivatedImpl(numBodies, aabb);
            break;
    }
}

// The links are numbered by rows; that of two cells is in the row of the second one, which has the higher index.
inline int hknpSpaceSplitter::getLinkIdxUnchecked(int cellIdx0, int cellIdx1) {
    return ((static_cast<short>(cellIdx1 + 1) * static_cast<short>(cellIdx1)) >> 1) + cellIdx0;
}

// Cell -1 is that of the bodies that do not move.
inline int hknpSpaceSplitter::getLinkIdx(int cellIdx0, int cellIdx1) {
    const int i0 = static_cast<unsigned char>(cellIdx0 + 1);
    const int i1 = static_cast<unsigned char>(cellIdx1 + 1);
    return s_cellPairToLinkIdlookup[i0 + i1 * 17];
}

inline void hknpSpaceSplitterData::Int64Vector4::add(const Int64Vector4 &v) {
    m_values[0] += v.m_values[0];
    m_values[1] += v.m_values[1];
    m_values[2] += v.m_values[2];
    m_values[3] += v.m_values[3];
}

inline void hknpSpaceSplitterData::Int64Vector4::addMul(const hkIntVector &a, int b) {
    const int v0 = a.getComponent<0>();
    const int v1 = a.getComponent<1>();
    const int v2 = a.getComponent<2>();
    const int v3 = a.getComponent<3>();
    m_values[0] += v0 * b;
    m_values[1] += v1 * b;
    m_values[2] += v2 * b;
    m_values[3] += v3 * b;
}

inline void hknpSpaceSplitterData::Int64Vector4::convertToF32(hkVector4f &vOut) const {
    vOut.set(static_cast<float>(m_values[0]), static_cast<float>(m_values[1]), static_cast<float>(m_values[2]), static_cast<float>(m_values[3]));
}

template <int N>
inline __int64 hknpSpaceSplitterData::Int64Vector4::getComponent() const {
    return m_values[N];
}
