inline NiAVObject *NiPSysMeshUpdateModifier::GetMeshAt(unsigned int uiIndex) const {
    if (uiIndex < m_kMeshes.GetSize()) {
        return m_kMeshes.GetAt(uiIndex);
    }

    return 0;
}

inline void NiPSysMeshUpdateModifier::SetMeshAt(unsigned int uiIndex, NiAVObject *pkMesh, NiPointer<NiAVObject> &aspAVObject) {
    if (uiIndex < m_kMeshes.GetSize()) {
        NiPointer<NiAVObject> spOldMesh = m_kMeshes.GetAt(uiIndex);
        m_kMeshes.SetAt(uiIndex, pkMesh);
        aspAVObject = spOldMesh;
    } else {
        m_kMeshes.SetAtGrow(uiIndex, pkMesh);
        aspAVObject = 0;
    }
}

inline unsigned int NiPSysMeshUpdateModifier::GetMeshCount() const {
    return m_kMeshes.GetSize();
}
