inline const NiSegment &NiCapsuleBV::GetSegment() const {
    return m_kCapsule.m_kSegment;
}

inline const NiPoint3 &NiCapsuleBV::GetOrigin() const {
    return m_kCapsule.m_kSegment.m_kOrigin;
}
