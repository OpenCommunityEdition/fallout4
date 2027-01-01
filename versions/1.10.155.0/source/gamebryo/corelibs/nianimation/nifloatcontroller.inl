inline NiFloatData *NiFloatController::GetFloatData() {
    return m_spFloatData;
}

inline NiFloatController::NiFloatController(NiFloatData *pData) : m_spFloatData(pData) {
    m_uiLastIdx = 0;
}

inline void NiFloatController::SetFloatData(NiFloatData *pData) {
    m_spFloatData = pData;
}
