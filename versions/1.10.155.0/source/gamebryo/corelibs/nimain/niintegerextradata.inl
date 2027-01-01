inline NiIntegerExtraData::~NiIntegerExtraData() {}

inline void NiIntegerExtraData::SetValue(const int iValue) {
    m_iValue = iValue;
}

inline NiIntegerExtraData::NiIntegerExtraData() : m_iValue(0) {}

inline NiIntegerExtraData::NiIntegerExtraData(const int iValue) : m_iValue(iValue) {}
