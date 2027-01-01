#pragma once

// Two end markers, so that loops over the list can look at two entries at once.
template <class KEY, class VALUE, class AABB>
inline void hknpHybridAabbTree<KEY, VALUE, AABB>::LeafData::addFooter() {
    m_aabbs[m_numAabbs].setEndMarker();
    m_aabbs[m_numAabbs + 1].setEndMarker();
}

template <class KEY, class VALUE, class AABB>
inline void hknpHybridAabbTree<KEY, VALUE, AABB>::LeafData::removeAtAndCopy(int index) {
    m_numAabbs--;
    for (int i = index; i < m_numAabbs; ++i) {
        m_aabbs[i] = m_aabbs[i + 1];
    }
    m_aabbs[m_numAabbs].setEndMarker();
}

template <class KEY, class VALUE, class AABB>
inline void hknpHybridAabbTree<KEY, VALUE, AABB>::LeafData::calcLeafAabb(AABB &aabbOut) const {
    aabbOut.setExtents(m_aabbs, m_numAabbs);
}

template <class KEY, class VALUE, class AABB>
inline void hknpHybridAabbTree<KEY, VALUE, AABB>::LeafData::quickSortAabbs() {
    hkAlgorithm::quickSort(m_aabbs, m_numAabbs);
}

template <class KEY, class VALUE, class AABB>
inline KEY hknpHybridAabbTree<KEY, VALUE, AABB>::allocateLeafDataIdx() {
    m_numLeaves++;
    if (m_freeLeafDataIdx.getSize()) {
        const KEY idx = m_freeLeafDataIdx.back();
        m_freeLeafDataIdx.popBack();
        m_leafDatas[idx].clear();
        return idx;
    }
    const KEY idx = m_leafDatas.getSize();
    m_leafDatas.expandOne().clear();
    return idx;
}

template <class KEY, class VALUE, class AABB>
inline void hknpHybridAabbTree<KEY, VALUE, AABB>::deallocateLeafDataIdx(KEY idx) {
    m_freeLeafDataIdx.pushBack(idx);
    m_numLeaves--;
}

template <class KEY, class VALUE, class AABB>
inline typename hknpHybridAabbTree<KEY, VALUE, AABB>::Node *hknpHybridAabbTree<KEY, VALUE, AABB>::NodeManager::getNode(KEY idx) {
    return &m_nodes[idx];
}

template <class KEY, class VALUE, class AABB>
inline const typename hknpHybridAabbTree<KEY, VALUE, AABB>::Node *hknpHybridAabbTree<KEY, VALUE, AABB>::NodeManager::getNode(KEY idx) const {
    return &m_nodes[idx];
}
