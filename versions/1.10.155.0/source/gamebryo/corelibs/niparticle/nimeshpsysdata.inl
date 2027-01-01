inline NiNode *NiMeshPSysData::GetContainerNode() const {
    return m_spParticleMeshes;
}

inline bool NiMeshPSysData::GetFillPoolsOnLoad() {
    return m_bFillPoolsOnLoad;
}

inline void NiMeshPSysData::SetFillPoolsOnLoad(bool bFill) {
    m_bFillPoolsOnLoad = bFill;
}

inline NiAVObject *NiMeshPSysData::GetMeshAt(unsigned short usIndex) const {
    return m_spParticleMeshes->GetAt(usIndex);
}

inline void NiMeshPSysData::SetMeshAt(unsigned short usIndex, NiAVObject *pkMesh) {
    m_spParticleMeshes->SetAt(usIndex, pkMesh);
}

inline unsigned int NiMeshPSysData::GetNumGenerations() {
    return m_kPools.GetSize();
}

inline int NiMeshPSysData::GetPoolCount(unsigned int uiGeneration) {
    return m_kPools.GetAt(uiGeneration)->GetSize();
}

inline void NiMeshPSysData::FillPool(unsigned int uiGeneration, NiAVObject *pkOriginal) {
    if (uiGeneration < m_kPools.GetSize()) {
        NiTObjectArray<NiPointer<NiAVObject> > *pkPool = m_kPools.GetAt(uiGeneration);

        if (pkPool) {
            for (unsigned int ui = 0; ui < pkPool->GetAllocatedSize(); ui++) {
                pkPool->SetAt(ui, (NiAVObject *)pkOriginal->Clone());
            }
        }
    }
}

inline void NiMeshPSysData::RemoveFromPool(unsigned int uiGeneration, NiPointer<NiAVObject> &aspAVObject) {
    if (uiGeneration >= m_kPools.GetSize() || !m_kPools.GetAt(uiGeneration)) {
        aspAVObject = 0;
    } else {
        aspAVObject = m_kPools.GetAt(uiGeneration)->RemoveEnd();
    }
}

inline void NiMeshPSysData::AddToPool(unsigned int uiGeneration, NiPointer<NiAVObject> spObject) {
    if (uiGeneration < m_kPools.GetSize()) {
        NiTObjectArray<NiPointer<NiAVObject> > *pkPool = m_kPools.GetAt(uiGeneration);

        if (pkPool && pkPool->GetSize() < pkPool->GetAllocatedSize()) {
            pkPool->Add(spObject);
        }
    }
}
