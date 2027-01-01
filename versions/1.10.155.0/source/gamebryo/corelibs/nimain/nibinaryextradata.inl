inline NiBinaryExtraData::~NiBinaryExtraData() {
    NiFree(m_pcBinaryData);
    m_pcBinaryData = nullptr;
}

inline NiBinaryExtraData::NiBinaryExtraData() {
    m_uiSize = 0;
    m_pcBinaryData = 0;
}

inline NiBinaryExtraData::NiBinaryExtraData(const unsigned int uiSize, char *pcBinaryData) {
    m_uiSize = uiSize;
    m_pcBinaryData = pcBinaryData;
}

inline void NiBinaryExtraData::SetValue(const unsigned int uiSize, char *pcBinaryData) {
    m_uiSize = uiSize;
    m_pcBinaryData = pcBinaryData;
}
