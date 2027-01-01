inline NiBinaryExtraData::~NiBinaryExtraData() {
    NiFree(m_pcBinaryData);
    m_pcBinaryData = nullptr;
}
