#pragma once

inline unsigned int hkcdStaticMeshTreeBase::getNodeFilter(const hkArray<unsigned int, hkContainerHeapAllocator> &filter, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &node) const {
    // The nodes of the tree above the sections come after the 256 bits of every section.
    const int offset = m_sections.getSize() << 3;
    return hkcdStaticTree::Filtering<1>::get(filter.begin() + offset, node.m_index);
}

template <class CONFIG, class DATA_RUN>
__forceinline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::Decoder::initialize(const hkcdStaticMeshTree<CONFIG, DATA_RUN> *mesh) {
    m_mesh = mesh;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    SharedCodec::setupParameters(mesh->m_domain, m_sharedParms);
}

template <class CONFIG, class DATA_RUN>
__forceinline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::Decoder::setSection(int section, bool requireSectionTree) {
    if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section)) {
        const hkcdStaticMeshTreeBase::Section *newSection = &m_mesh->m_sections[section];
        m_nodeSectionIndex = section;

        m_sectionIndex = section;
        m_section = newSection;
        m_packedVertices = m_mesh->m_packedVertices.begin() + newSection->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (newSection->m_page << 16);
        m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + newSection->m_sharedVertices.getFirstShared();
        m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + newSection->m_dataRuns.getFirst();
        m_firstSharedIndex = newSection->m_sharedVertices.getFirstLocal();
        m_primitives = m_mesh->m_primitives.begin() + newSection->m_primitives.getFirst();
        m_packedParms.load(newSection->m_codecParms);

        // So that it can be read with the index of a vertex in the section.
        m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
    }
}

template <class CONFIG, class DATA_RUN>
__forceinline void hkcdStaticMeshTree<CONFIG, DATA_RUN>::Decoder::setSection(const hkcdStaticMeshTreeBase::Section *&section) {
    setSection(static_cast<int>(section - m_mesh->m_sections.begin()), true);
}

template <class CONFIG, class DATA_RUN>
inline int hkcdStaticMeshTree<CONFIG, DATA_RUN>::Decoder::getPrimitiveTriangleCount(int localIndex) const {
    return m_primitives[localIndex].getNumTriangles();
}

template <class CONFIG, class DATA_RUN>
inline const hkcdStaticMeshTreeBase::Primitive * hkcdStaticMeshTree<CONFIG, DATA_RUN>::Decoder::getPrimitive(int localIndex) const {
    return &m_primitives[localIndex];
}

template <class CONFIG, class DATA_RUN>
inline unsigned int hkcdStaticMeshTree<CONFIG, DATA_RUN>::Decoder::getPrimitiveKey(int localIndex, int triangle) const {
    return m_sectionIndex << 8 | localIndex * 2 | triangle;
}

template <class CONFIG, class DATA_RUN>
inline unsigned int hkcdStaticMeshTree<CONFIG, DATA_RUN>::Decoder::getCustomPrimitiveKey(int localIndex) const {
    return getPrimitiveKey(localIndex, 0);
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTree<CONFIG, DATA_RUN>::Iterator::Iterator(const hkcdStaticMeshTree<CONFIG, DATA_RUN> *mesh) : m_currentSection(0), m_currentPrimitive(0), m_currentTriangle(0), m_valid(false) {
    this->initialize(mesh);
    if (mesh->m_sections.getSize()) {
        m_valid = true;
        this->setSection(0, false);
    }
}

template <class CONFIG, class DATA_RUN>
inline unsigned int hkcdStaticMeshTree<CONFIG, DATA_RUN>::Iterator::getKey() const {
    return this->getPrimitiveKey(m_currentPrimitive, m_currentTriangle);
}

template <class CONFIG, class DATA_RUN>
inline unsigned int hkcdStaticMeshTree<CONFIG, DATA_RUN>::getFirstKey() const {
    return m_sections.getSize() ? 0 : 0xFFFFFFFF;
}

template <class CONFIG, class DATA_RUN>
inline unsigned int hkcdStaticMeshTree<CONFIG, DATA_RUN>::getNextKey(unsigned int primitiveKey) const {
    ExpandedPrimitiveKey epk(primitiveKey);
    const int firstPrimitive = m_sections[epk.m_section].m_primitives.getFirst();
    if (epk.m_triangle++ >= m_primitives[firstPrimitive + epk.m_primitive].getNumTriangles() - 1) {
        epk.m_triangle = 0;
        if (++epk.m_primitive >= static_cast<int>(m_sections[epk.m_section].m_primitives.getCount())) {
            epk.m_primitive = 0;
            if (++epk.m_section >= m_sections.getSize()) {
                return 0xFFFFFFFF;
            }
        }
    }
    return epk.getPrimitiveKey();
}

template <class CONFIG, class DATA_RUN>
inline hkcdStaticMeshTreeBase::Primitive::Type hkcdStaticMeshTree<CONFIG, DATA_RUN>::getPrimitiveType(unsigned int primitiveKey) const {
    const ExpandedPrimitiveKey epk(primitiveKey);
    Decoder decoder;
    decoder.initialize(this);
    decoder.setSection(epk.m_section, false);
    return decoder.getPrimitive(epk.m_primitive)->getType();
}
