inline bool NiPlane::operator==(const NiPlane &kPlane) {
    return m_kNormal == kPlane.m_kNormal && m_fConstant == kPlane.m_fConstant;
}

inline bool NiPlane::operator!=(const NiPlane &kPlane) {
    return !(*this == kPlane);
}

inline NiPlane NiPlane::operator-() const {
    return NiPlane(-m_kNormal, -m_fConstant);
}

inline void NiPlane::SetNormal(const NiPoint3 &kNormal) {
    m_kNormal = kNormal;
}

inline const NiPoint3 &NiPlane::GetNormal() const {
    return m_kNormal;
}

inline void NiPlane::SetConstant(float fConstant) {
    m_fConstant = fConstant;
}

inline float NiPlane::GetConstant() const {
    return m_fConstant;
}

inline float NiPlane::Distance(const NiPoint3 &kPoint) const {
    return m_kNormal * kPoint - m_fConstant;
}

inline int NiPlane::WhichSide(const NiPoint3 &kPoint) const {
    float fDistance = Distance(kPoint);
    if (fDistance < 0.0f)
        return NEGATIVE_SIDE;
    else if (fDistance > 0.0f)
        return POSITIVE_SIDE;
    else
        return NO_SIDE;
}
