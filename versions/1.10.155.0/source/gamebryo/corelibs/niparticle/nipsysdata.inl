inline NiParticleInfo *NiPSysData::GetParticleInfo() {
    return m_pkParticleInfo;
}

inline float *NiPSysData::GetRotationSpeeds() {
    return m_pfRotationSpeeds;
}

inline unsigned short NiPSysData::AddParticle() {
    if (m_usNumAddedParticles == 0) {
        m_usAddedParticlesBase = m_usActive;

        if (m_usAddedParticlesBase < m_usVertices) {
            m_usNumAddedParticles = 1;
            return m_usAddedParticlesBase;
        }
    } else if (m_usAddedParticlesBase + m_usNumAddedParticles < m_usVertices) {
        unsigned short usIndex = m_usAddedParticlesBase + m_usNumAddedParticles;
        m_usNumAddedParticles++;
        return usIndex;
    }

    return INVALID_PARTICLE;
}

inline void NiPSysData::ClearAllParticles() {
    SetActiveVertexCount(0);
    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = 0;
}
