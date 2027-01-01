inline NiIntegersExtraData::~NiIntegersExtraData() {
    NiFree(m_piValue);
    m_piValue = nullptr;
}
