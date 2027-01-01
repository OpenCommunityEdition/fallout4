inline NiTextKeyExtraData::~NiTextKeyExtraData() {
    delete[] m_pKeys;
}

inline NiTextKeyExtraData::NiTextKeyExtraData() : m_uiNumKeys(0), m_pKeys(0) {}
