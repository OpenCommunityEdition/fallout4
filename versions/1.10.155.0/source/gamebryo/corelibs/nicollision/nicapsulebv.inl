inline const NiSegment &NiCapsuleBV::GetSegment() const {
    return m_kCapsule.m_kSegment;
}

inline const NiPoint3 &NiCapsuleBV::GetOrigin() const {
    return m_kCapsule.m_kSegment.m_kOrigin;
}

inline NiCapsuleBV::NiCapsuleBV(const NiCapsuleBV &kABV) {
    m_kCenter = kABV.m_kCenter;
    m_kAxis = kABV.m_kAxis;
    m_fExtent = kABV.m_fExtent;
    m_kCapsule.m_fRadius = kABV.m_kCapsule.m_fRadius;
    CalculateCapsule();
}

inline NiBoundingVolume *NiCapsuleBV::Create() const {
    return new NiCapsuleBV(1.0f, 1.0f, NiPoint3::ZERO, NiPoint3::UNIT_X);
}

inline void NiCapsuleBV::CalculateCapsule() {
    m_kCapsule.m_kSegment.m_kOrigin = m_kAxis;
    m_kCapsule.m_kSegment.m_kOrigin *= m_kCapsule.m_fRadius - m_fExtent;
    m_kCapsule.m_kSegment.m_kOrigin += m_kCenter;

    m_kCapsule.m_kSegment.m_kDirection = m_kAxis;
    m_kCapsule.m_kSegment.m_kDirection *= 2.0f * (m_fExtent - m_kCapsule.m_fRadius);
}
