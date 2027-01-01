inline NiNode *NiMeshPSysData::GetContainerNode() const {
    return m_spParticleMeshes;
}

inline bool NiMeshPSysData::GetFillPoolsOnLoad() {
    return m_bFillPoolsOnLoad;
}

inline void NiMeshPSysData::SetFillPoolsOnLoad(bool bFill) {
    m_bFillPoolsOnLoad = bFill;
}
