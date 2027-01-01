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

inline NiPSysModifier *NiParticleSystem::GetModifierByName(const BSFixedString &kName) {
    void *kPos = m_kModifierList.GetHeadPos();

    while (kPos) {
        NiPSysModifier *pkModifier = m_kModifierList.GetNext(kPos);

        if (pkModifier && pkModifier->GetName() == kName) {
            return pkModifier;
        }
    }

    return 0;
}

inline unsigned int NiParticleSystem::GetModifierCount() const {
    return m_kModifierList.GetSize();
}

inline NiPSysModifier *NiParticleSystem::GetModifierAt(unsigned int uiIndex) {
    if (uiIndex < m_kModifierList.GetSize()) {
        void *kPos = m_kModifierList.GetHeadPos();
        unsigned int uiCurrent = 0;

        while (kPos) {
            NiPSysModifier *pkModifier = m_kModifierList.GetNext(kPos);

            if (uiCurrent++ == uiIndex) {
                return pkModifier;
            }
        }
    }

    return 0;
}

inline unsigned short NiParticleSystem::GetMaxNumParticles() const {
    return ((NiPSysData *)m_spModelData.getPtr())->GetMaxNumParticles();
}

inline unsigned short NiParticleSystem::GetNumParticles() const {
    return ((NiPSysData *)m_spModelData.getPtr())->GetNumParticles();
}
