inline const char *NiSequence::GetName() const {
    return m_pcName;
}

inline NiTextKeyExtraData *NiSequence::GetTextKeys() const {
    return m_spTextKeys;
}

inline unsigned int NiSequence::GetCount() const {
    return m_kObjectName.GetSize();
}

inline const char *NiSequence::GetObjectName(unsigned int uiIndex) {
    return m_kObjectName.GetAt(uiIndex);
}

inline NiTransformController *NiSequence::GetController(unsigned int uiIndex) {
    return m_kCtrl.GetAt(uiIndex);
}

inline void NiSequence::SetName(const char *apcName) {
    NiFree(m_pcName);
    m_pcName = 0;

    if (apcName) {
        size_t stLen = strlen(apcName) + 1;
        m_pcName = NiAlloc(char, stLen);
        strcpy_s(m_pcName, stLen, apcName);
    }
}
