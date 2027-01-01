inline NiFloatsExtraData::~NiFloatsExtraData() {
    NiFree(m_pfValue);
    m_pfValue = nullptr;
}
