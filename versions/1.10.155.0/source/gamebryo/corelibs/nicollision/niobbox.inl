inline const NiOBBRoot *NiOBBox::GetRoot() const {
    return m_pRoot;
}

inline NiOBBox::NiOBBox(NiOBBRoot *pRoot) : m_center(NiPoint3::ZERO), m_wCenter(NiPoint3::ZERO), m_pRoot(pRoot) {
    for (int i = 0; i < 9; i++) {
        ((float *)m_basis)[i] = 0.0f;
    }

    for (int i = 0; i < 3; i++) {
        m_extent[i] = 0.0f;
    }

    for (int i = 0; i < 9; i++) {
        ((float *)m_wBasis)[i] = 0.0f;
    }

    for (int i = 0; i < 3; i++) {
        m_wExtent[i] = 0.0f;
    }
}
