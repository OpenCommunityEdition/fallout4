inline NiPosKey *NiPoint3Interpolator::GetKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spPoint3Data) {
        return m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
    }

    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return 0;
}

inline void NiPoint3Interpolator::SetKeys(NiPosKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (uiNumKeys == 0) {
        if (m_spPoint3Data) {
            m_spPoint3Data->SetAnim(0, 0, NiAnimationKey::NOINTERP);
        }

        return;
    }

    if (!m_spPoint3Data) {
        m_spPoint3Data = NiNew NiPosData;
    }

    m_spPoint3Data->SetAnim(pkKeys, uiNumKeys, eType);
    m_uiLastIdx = 0;
}
