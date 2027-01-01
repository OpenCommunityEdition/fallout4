inline NiPoint3 NiMorphData::MorphTarget::GetTargetVert(unsigned int uiIndex) const {
    return m_aTargetVerts[uiIndex];
}

inline NiMorphData::MorphTarget *NiMorphData::GetTarget(unsigned int uiIndex) const {
    if (uiIndex < m_uiNumTargets) {
        return &m_aMorphTargets[uiIndex];
    }

    return 0;
}
