inline void NiPSysColorModifier::SetColorData(NiColorData *pkColorData) {
    m_spColorData = pkColorData;
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;

    if (m_spColorData) {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey *pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, ucSize);

        if (uiNumKeys > 0) {
            m_fLoKeyTime = pkKeys->GetTime();
            m_fHiKeyTime = pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime();
        }
    }
}
