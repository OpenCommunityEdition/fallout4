inline NiColorExtraData::~NiColorExtraData() {}

inline NiColorExtraData::NiColorExtraData() {
    m_kColorA = NiColorA::BLACK;
}

inline const NiColorA NiColorExtraData::GetValue() const {
    return m_kColorA;
}
