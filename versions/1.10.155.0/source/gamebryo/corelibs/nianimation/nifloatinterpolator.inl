inline NiFloatKey *NiFloatInterpolator::GetKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spFloatData) {
        return m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
    }

    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return 0;
}

inline void NiFloatInterpolator::ReplaceKeys(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (uiNumKeys == 0) {
        if (m_spFloatData) {
            m_spFloatData->ReplaceAnim(0, 0, NiAnimationKey::NOINTERP);
        }

        return;
    }

    if (!m_spFloatData) {
        m_spFloatData = NiNew NiFloatData;
    }

    m_spFloatData->ReplaceAnim(pkKeys, uiNumKeys, eType);
    m_uiLastIdx = 0;
}

inline void NiFloatInterpolator::SetKeys(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (uiNumKeys == 0) {
        if (m_spFloatData) {
            m_spFloatData->SetAnim(0, 0, NiAnimationKey::NOINTERP);
        }

        return;
    }

    if (!m_spFloatData) {
        m_spFloatData = NiNew NiFloatData;
    }

    m_spFloatData->SetAnim(pkKeys, uiNumKeys, eType);
    m_uiLastIdx = 0;
}
