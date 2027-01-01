inline const NiPoint3 &NiSphereBV::GetCenter() const {
    return m_kSphere.m_kCenter;
}

inline NiSphereBV::NiSphereBV(const NiSphereBV &kABV) {
    m_kSphere = kABV.m_kSphere;
}

inline NiBoundingVolume *NiSphereBV::Create() const {
    return new NiSphereBV(1.0f, NiPoint3::ZERO);
}
