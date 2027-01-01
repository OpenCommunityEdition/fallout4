#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiBound.inl"

inline NiBound::NiBound() : m_kCenter(NiPoint3::ZERO), m_fRadius(0.0f) {}

inline void NiBound::SetCenter(const NiPoint3 &kCenter) {
    m_kCenter = kCenter;
}

inline void NiBound::SetCenter(float fX, float fY, float fZ) {
    m_kCenter = NiPoint3(fX, fY, fZ);
}

inline void NiBound::SetRadius(float fRadius) {
    m_fRadius = fRadius;
    BSASSERT(43, !_isnan(m_fRadius) && _finite(m_fRadius), "Bad radius set on NiBound in SetRadius.");
}

inline const NiPoint3 &NiBound::GetCenter() const {
    return m_kCenter;
}

inline float NiBound::GetRadius() const {
    return m_fRadius;
}

inline void NiBound::SetCenterAndRadius(const NiPoint3 &kCenter, float fRadius) {
    m_kCenter = kCenter;
    m_fRadius = fRadius;
    BSASSERT(62, !_isnan(m_fRadius) && _finite(m_fRadius), "Bad radius set on NiBound in SetCenterAndRadius.");
}

inline bool NiBound::operator!=(const NiBound &kBound) {
    return !(*this == kBound);
}

// 1: on the side that the normal points to, 2: on the other, 0: on both.
inline int NiBound::WhichSide(const NiPlane &kPlane) const {
    float fDistance = kPlane.Distance(m_kCenter);
    if (fDistance <= -m_fRadius)
        return NiPlane::NEGATIVE_SIDE;
    else if (fDistance >= m_fRadius)
        return NiPlane::POSITIVE_SIDE;
    else
        return NiPlane::NO_SIDE;
}

inline void NiBound::Update(const NiBound &bound, const NiTransform &xform) {
    m_kCenter = xform.m_fScale * (xform.m_Rotate * bound.m_kCenter);
    m_kCenter += xform.m_Translate;
    m_fRadius = bound.m_fRadius * xform.m_fScale;
    BSASSERT(153, !_isnan(m_fRadius) && _finite(m_fRadius), "Bad radius set on NiBound in Update.");
}

inline void NiBound::Update(const NiTransform &xform) {
    m_kCenter = xform.m_fScale * (xform.m_Rotate * m_kCenter);
    m_kCenter += xform.m_Translate;
    m_fRadius *= xform.m_fScale;
    BSASSERT(223, !_isnan(m_fRadius) && _finite(m_fRadius), "Bad radius set on NiBound in Update.");
}

inline const NiBound &NiBound::operator=(const NiBound &aRhs) {
    SetCenterAndRadius(aRhs.m_kCenter, aRhs.m_fRadius);
    return *this;
}

inline bool NiBound::operator==(const NiBound &bound) {
    return m_kCenter == bound.m_kCenter && m_fRadius == bound.m_fRadius;
}
