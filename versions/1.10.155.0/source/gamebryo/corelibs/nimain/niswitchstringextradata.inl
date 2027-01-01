inline NiSwitchStringExtraData::~NiSwitchStringExtraData() {
    for (unsigned int i = 0; i < m_uiSize; ++i)
        NiFree(m_ppcValue[i]);
    NiFree(m_ppcValue);
    m_ppcValue = nullptr;
}
