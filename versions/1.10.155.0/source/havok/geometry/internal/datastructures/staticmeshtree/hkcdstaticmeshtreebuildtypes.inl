#pragma once

template <class CONFIG, class DATA_RUN>
template <class P2>
inline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildGeometryProvider<P2>::overrideDomain(hkAabb &domain) const {
    m_provider.overrideDomain(domain);
}

template <class CONFIG, class DATA_RUN>
template <class P2>
inline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildGeometryProvider<P2>::getNumTriangles() const {
    return m_provider.getNumTriangles();
}

template <class CONFIG, class DATA_RUN>
template <class P2>
inline unsigned char hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildGeometryProvider<P2>::getTriangleLayerData(int ti) const {
    return m_provider.getTriangleLayerData(ti);
}

template <class CONFIG, class DATA_RUN>
template <class P2>
inline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildGeometryProvider<P2>::getNumCustomPrimitives() const {
    return m_provider.getNumCustomPrimitives();
}

template <class CONFIG, class DATA_RUN>
template <class P2>
inline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildGeometryProvider<P2>::getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos &infos) const {
    m_provider.getCustomPrimitiveInfos(cpi, infos);
}

template <class CONFIG, class DATA_RUN>
template <class P2>
inline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildGeometryProvider<P2>::getCustomPrimitiveVertex(int cpi, int vi, hkVector4f &vertexOut) const {
    m_provider.getCustomPrimitiveVertex(cpi, vi, vertexOut);
}

template <class CONFIG, class DATA_RUN>
template <class P2>
inline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildGeometryProvider<P2>::clrValid(int ti) {
    m_validTriangles.clear(ti);
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::EdgeBase::EdgeBase(int _t, int _s) {
    m_t = _t;
    m_s = _s;
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::EdgeBase::EdgeBase() {}

template <class CONFIG, class DATA_RUN>
inline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::EdgeBase::t() const {
    return m_t;
}

template <class CONFIG, class DATA_RUN>
inline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::EdgeBase::s() const {
    return m_s;
}

template <class CONFIG, class DATA_RUN>
inline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::EdgeBase::s(int i) const {
    return (static_cast<int>(m_s) + i) % 3;
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::HalfEdge::HalfEdge() {}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::HalfEdge::HalfEdge(int a, int b, int t, int s) : m_va(hkMath::min2(a, b)), m_vb(hkMath::max2(a, b)), m_e(t, s) {}

template <class CONFIG, class DATA_RUN>
inline bool hkcdStaticMeshTree<CONFIG, DATA_RUN>::HalfEdge::operator<(const HalfEdge &other) const {
    return compare(other) < 0;
}

template <class CONFIG, class DATA_RUN>
inline bool hkcdStaticMeshTree<CONFIG, DATA_RUN>::HalfEdge::operator==(const HalfEdge &other) const {
    return compare(other) == 0;
}

template <class CONFIG, class DATA_RUN>
__forceinline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::HalfEdge::compare(const HalfEdge &other) const {
    if (m_va < other.m_va) {
        return -1;
    }
    if (m_va > other.m_va) {
        return 1;
    }
    if (m_vb < other.m_vb) {
        return -1;
    }
    return m_vb > other.m_vb ? 1 : 0;
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::Quad::Quad() {}

template <class CONFIG, class DATA_RUN>
inline unsigned int hkcdStaticMeshTree<CONFIG, DATA_RUN>::Quad::operator<(const Quad &other) const {
    return m_value < other.m_value;
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::DataSorter::DataSorter(const hknpCompressedMeshShapeTreeDataRunData *data) : m_data(data) {}

template <class CONFIG, class DATA_RUN>
inline bool hkcdStaticMeshTree<CONFIG, DATA_RUN>::DataSorter::operator()(int x, int y) const {
    return m_data[x].m_data < m_data[y].m_data;
}

template <class CONFIG, class DATA_RUN>
template <class P2>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::SubTree::VertexCounter<P2>::VertexCounter(const P2 &provider, const hkArray<Quad, hkContainerHeapAllocator> &quads) : m_provider(provider), m_quads(quads) {}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::BranchLeavesRemapCollector::BranchLeavesRemapCollector() : m_index(0) {}

template <class CONFIG, class DATA_RUN>
template <class T, class U>
inline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::BranchLeavesRemapCollector::append(const T *tree, U leaf) {
    const_cast<T *>(tree)->getNode(leaf)->setData(static_cast<U>(m_index++));
}

template <class CONFIG, class DATA_RUN>
inline bool hkcdStaticMeshTree<CONFIG, DATA_RUN>::BuildEdge::operator==(const BuildEdge &other) {
    return other.m_vertices[0] == m_vertices[1] && other.m_vertices[1] == m_vertices[0];
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::RootToSectionData::RootToSectionData() {}

template <class CONFIG, class DATA_RUN>
inline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::RootToSectionData::numPrimitives() const {
    return m_data.getSize();
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::LeavesDataCollector::LeavesDataCollector(RootToSectionData &rts) : m_rts(rts) {}

template <class CONFIG, class DATA_RUN>
template <class T, class U>
inline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::LeavesDataCollector::append(const T *tree, U leaf) {
    m_rts.m_leaves.pushBack(leaf);
    m_rts.m_data.pushBack(tree->getNode(leaf, false)->getData());
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::VertexMap::VertexMap() : m_section(-1), m_index(-1) {}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::Utilities::QuantizersInfos::QuantizersInfos() : m_numTags(0) {
    for (int i = 0; i < 3; ++i) {
        m_size[i] = m_count[i] = 0;
    }
}
