inline NiStringsExtraData::~NiStringsExtraData() {
    for (unsigned int i = 0; i < m_uiSize; ++i)
        NiFree(m_ppcValue[i]);
    NiFree(m_ppcValue);
    m_ppcValue = nullptr;
}

inline NiStringsExtraData::NiStringsExtraData() {
    m_ppcValue = 0;
    m_uiSize = 0;
}
