inline float *NiParticlesData::GetRadii() {
    return m_pfRadii;
}

inline float *NiParticlesData::GetSizes() {
    return m_pfSizes;
}

inline float *NiParticlesData::GetRotationAngles() {
    return m_pfRotationAngles;
}

inline NiPoint3 *NiParticlesData::GetRotationAxes() {
    return m_pkRotationAxes;
}

inline unsigned char *NiParticlesData::GetTextureIndices() {
    return m_pucTextureIndices;
}

inline NiColorA *NiParticlesData::GetSubTextureOffsets() {
    return m_pkSubTextureOffsets;
}

inline unsigned int NiParticlesData::GetSubTextureOffsetCount() const {
    return m_uiSubTextureOffsetCount;
}

inline void NiParticlesData::SetActiveVertexCount(unsigned short usActive) {
    m_usActive = usActive <= m_usVertices ? usActive : m_usVertices;
}
