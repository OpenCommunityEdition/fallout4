inline NiIntegersExtraData::~NiIntegersExtraData() {
    NiFree(m_piValue);
    m_piValue = nullptr;
}

inline NiIntegersExtraData::NiIntegersExtraData() {
    m_piValue = 0;
    m_uiSize = 0;
}
