inline const NiPoint3 &NiBoxBV::GetCenter() const {
    return m_kBox.m_kCenter;
}

inline NiBoxBV::NiBoxBV(const NiBoxBV &kABV) {
    m_kBox = kABV.m_kBox;
}

inline NiBoundingVolume *NiBoxBV::Create() const {
    return new NiBoxBV(NiPoint3::UNIT_ALL, NiPoint3::ZERO, NiPoint3::UNIT_X, NiPoint3::UNIT_Y, NiPoint3::UNIT_Z);
}

inline void NiBoxBV::SetBox(const NiBox &kBox) {
    m_kBox = kBox;
}

inline void NiBoxBV::SetAxis(int iWhich, const NiPoint3 &kAxis) {
    m_kBox.m_akAxis[iWhich] = kAxis;
}

inline const NiPoint3 &NiBoxBV::GetAxis(int iWhich) const {
    return m_kBox.m_akAxis[iWhich];
}

inline void NiBoxBV::SetExtent(int iWhich, float fExtent) {
    m_kBox.m_afExtent[iWhich] = fExtent;
}

inline float NiBoxBV::GetExtent(int iWhich) const {
    return m_kBox.m_afExtent[iWhich];
}
