inline NiRotKey *NiTransformData::GetRotAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    uiNumKeys = m_usNumRotKeys;
    eType = m_eRotType;
    ucSize = m_ucRotSize;
    return m_pkRotKeys;
}

inline NiPosKey *NiTransformData::GetPosAnim(unsigned int &iNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    iNumKeys = m_usNumPosKeys;
    eType = m_ePosType;
    ucSize = m_ucPosSize;
    return m_pkPosKeys;
}

inline NiFloatKey *NiTransformData::GetScaleAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    uiNumKeys = m_usNumScaleKeys;
    eType = m_eScaleType;
    ucSize = m_ucScaleSize;
    return m_pkScaleKeys;
}
