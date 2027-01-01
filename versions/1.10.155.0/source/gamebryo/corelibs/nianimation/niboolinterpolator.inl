inline NiBoolKey *NiBoolInterpolator::GetKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spBoolData) {
        return m_spBoolData->GetAnim(uiNumKeys, eType, ucSize);
    }

    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return 0;
}

inline void NiBoolInterpolator::ReplaceKeys(NiBoolKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys) {
    if (uiNumKeys == 0) {
        if (m_spBoolData) {
            m_spBoolData->ReplaceAnim(0, 0, NiAnimationKey::NOINTERP);
        }

        return;
    }

    if (!m_spBoolData) {
        m_spBoolData = NiNew NiBoolData;
    }

    m_spBoolData->ReplaceAnim(pkKeys, uiNumKeys, eType);
    m_uiLastIdx = 0;
}
