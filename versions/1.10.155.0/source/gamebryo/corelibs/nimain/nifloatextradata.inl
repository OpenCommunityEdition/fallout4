inline NiFloatExtraData::~NiFloatExtraData() {}

inline void NiFloatExtraData::SetValue(const float fValue) {
    m_fValue = fValue;
}

inline NiFloatExtraData::NiFloatExtraData() : m_fValue(0.0f) {}
