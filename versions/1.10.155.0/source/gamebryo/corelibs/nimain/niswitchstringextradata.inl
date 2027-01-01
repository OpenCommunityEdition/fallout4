inline NiSwitchStringExtraData::~NiSwitchStringExtraData() {
    for (unsigned int i = 0; i < m_uiSize; ++i)
        NiFree(m_ppcValue[i]);
    NiFree(m_ppcValue);
    m_ppcValue = nullptr;
}

inline NiSwitchStringExtraData::NiSwitchStringExtraData() {
    m_ppcValue = 0;
    m_uiSize = 0;
    m_iIndex = -1;
}
