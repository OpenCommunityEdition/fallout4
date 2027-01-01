#pragma once

inline char &UpdateHelper::getLeafOpened(unsigned int leafIdx) {
    return m_leafOpened[m_idxMap[leafIdx]];
}

template <class KEY, class VALUE, class AABB>
inline int TraverseHelper<KEY, VALUE, AABB>::getLeftStartIdx(int idx) const {
    return m_treeStructure[idx].m_startIdx;
}

template <class KEY, class VALUE, class AABB>
inline int TraverseHelper<KEY, VALUE, AABB>::getRightStartIdx(int idx) const {
    return m_treeStructure[idx].m_startIdx + m_treeStructure[idx].m_numLeft;
}

template <class KEY, class VALUE, class AABB>
inline int TraverseHelper<KEY, VALUE, AABB>::getNumLeft(int idx) const {
    return m_treeStructure[idx].m_numLeft;
}

template <class KEY, class VALUE, class AABB>
inline int TraverseHelper<KEY, VALUE, AABB>::getNumRight(int idx) const {
    return m_treeStructure[idx].m_numRight;
}

inline int getMajorAxis(unsigned int *const extent) {
    int axis = extent[0] < extent[1];
    if (extent[axis] < extent[2]) {
        axis = 2;
    }
    return axis;
}

// The centers are kept doubled.
inline void fillKeysWithLeafData(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData &leafData, KeyCenter2 *keys) {
    for (int i = 0; i < leafData.m_numAabbs; ++i) {
        const hkAabb16 &aabb = leafData.m_aabbs[i];
        unsigned int key;
        aabb.getKey(key);
        keys->m_key = hknpBodyId(key);
        keys->m_center2[0] = aabb.m_min[0] + aabb.m_max[0];
        keys->m_center2[1] = aabb.m_min[1] + aabb.m_max[1];
        keys->m_center2[2] = aabb.m_min[2] + aabb.m_max[2];
        ++keys;
    }
}

inline void setEmpty(unsigned int *const max2, unsigned int *const min2) {
    max2[0] = max2[1] = max2[2] = 0;
    min2[0] = min2[1] = min2[2] = 0xFFFFFFFF;
}

inline void includePoint(unsigned int *const max2, unsigned int *const min2, unsigned int *const point2) {
    max2[0] = hkMath::max2(max2[0], point2[0]);
    max2[1] = hkMath::max2(max2[1], point2[1]);
    max2[2] = hkMath::max2(max2[2], point2[2]);
    min2[0] = hkMath::min2(min2[0], point2[0]);
    min2[1] = hkMath::min2(min2[1], point2[1]);
    min2[2] = hkMath::min2(min2[2], point2[2]);
}

inline void setToAabb16(unsigned int *const max2, unsigned int *const min2, hkAabb16 &aabbOut) {
    aabbOut.m_max[0] = static_cast<unsigned short>(max2[0] >> 1);
    aabbOut.m_max[1] = static_cast<unsigned short>(max2[1] >> 1);
    aabbOut.m_max[2] = static_cast<unsigned short>(max2[2] >> 1);
    aabbOut.m_min[0] = static_cast<unsigned short>(min2[0] >> 1);
    aabbOut.m_min[1] = static_cast<unsigned short>(min2[1] >> 1);
    aabbOut.m_min[2] = static_cast<unsigned short>(min2[2] >> 1);
}
