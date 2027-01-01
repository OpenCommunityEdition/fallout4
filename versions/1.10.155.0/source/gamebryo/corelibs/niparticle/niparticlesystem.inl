inline bool NiParticleSystem::GetWorldSpace() const {
    return m_bWorldSpace;
}

inline void NiParticleSystem::SetWorldSpace(bool bWorldSpace) {
    m_bWorldSpace = bWorldSpace;
}

inline float NiParticleSystem::GetLastTime() const {
    return m_fLastTime;
}

inline void NiParticleSystem::SetDynamicBounds(bool bDynamicBounds) {
    m_bDynamicBounds = bDynamicBounds;
}

inline void NiParticleSystem::ResetParticleSystem() {
    m_bResetSystem = true;
}
