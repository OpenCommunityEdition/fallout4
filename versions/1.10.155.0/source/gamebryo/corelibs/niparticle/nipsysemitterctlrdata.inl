inline void NiPSysEmitterCtlrData::ReplaceBirthRateKeys(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (m_pkBirthRateKeys) {
        NiAnimationKey::DeleteFunction pDelete = NiFloatKey::GetDeleteFunction(m_eBirthRateKeyType);
        pDelete(m_pkBirthRateKeys);
    }

    SetBirthRateKeys(pkKeys, uiNumKeys, eType);
}

inline void NiPSysEmitterCtlrData::ReplaceEmitterActiveKeys(NiBoolKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (m_pkEmitterActiveKeys) {
        // The function for float keys; the original has it here, too.
        NiAnimationKey::DeleteFunction pDelete = NiFloatKey::GetDeleteFunction(m_eEmitterActiveKeyType);
        pDelete(m_pkEmitterActiveKeys);
    }

    SetEmitterActiveKeys(pkKeys, uiNumKeys, eType);
}

inline void NiPSysEmitterCtlrData::SetBirthRateKeys(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (pkKeys && uiNumKeys) {
        m_ucBirthRateSize = NiFloatKey::GetKeySize(eType);
        m_uiNumBirthRateKeys = uiNumKeys;
        m_pkBirthRateKeys = pkKeys;
        m_eBirthRateKeyType = eType;
    } else {
        m_uiNumBirthRateKeys = 0;
        m_pkBirthRateKeys = nullptr;
        m_eBirthRateKeyType = NiAnimationKey::NOINTERP;
        m_ucBirthRateSize = 0;
    }
}

inline void NiPSysEmitterCtlrData::SetEmitterActiveKeys(NiBoolKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (pkKeys && uiNumKeys) {
        m_ucEmitterActiveSize = NiBoolKey::GetKeySize(eType);
        m_uiNumEmitterActiveKeys = uiNumKeys;
        m_pkEmitterActiveKeys = pkKeys;
        m_eEmitterActiveKeyType = eType;
    } else {
        m_uiNumEmitterActiveKeys = 0;
        m_pkEmitterActiveKeys = nullptr;
        m_ucEmitterActiveSize = 0;
    }
}
