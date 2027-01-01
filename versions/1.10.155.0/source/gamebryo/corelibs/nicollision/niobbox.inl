inline const NiOBBRoot *NiOBBox::GetRoot() const {
    return m_pRoot;
}

inline NiOBBox::NiOBBox(NiOBBRoot *pRoot) : m_center(NiPoint3::ZERO), m_wCenter(NiPoint3::ZERO), m_pRoot(pRoot) {
    memset(m_basis, 0, sizeof(m_basis));

    memset(m_extent, 0, sizeof(m_extent));

    memset(m_wBasis, 0, sizeof(m_wBasis));

    memset(m_wExtent, 0, sizeof(m_wExtent));
}
