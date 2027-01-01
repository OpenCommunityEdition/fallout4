inline NiFloatsExtraData::~NiFloatsExtraData() {
    NiFree(m_pfValue);
    m_pfValue = nullptr;
}

inline NiFloatsExtraData::NiFloatsExtraData() {
    m_pfValue = 0;
    m_uiSize = 0;
}
