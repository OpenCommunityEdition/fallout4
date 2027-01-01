inline NiPoint4::NiPoint4(float fX, float fY, float fZ, float fW) {
    v.x = fX;
    v.y = fY;
    v.z = fZ;
    v.w = fW;
}

inline NiPoint4::NiPoint4(const NiPoint3 &pt, float fW) {
    Set(pt.x, pt.y, pt.z, fW);
}

inline void NiPoint4::MakeZero() {
    SetXMVector(_mm_setzero_ps());
}

inline void NiPoint4::Set(float fX, float fY, float fZ, float fW) {
    v.x = fX;
    v.y = fY;
    v.z = fZ;
    v.w = fW;
}

inline void NiPoint4::SetVector(const NiPoint3 &pt) {
    SetVector(pt.x, pt.y, pt.z);
}

inline void NiPoint4::SetVector(float fX, float fY, float fZ) {
    v.x = fX;
    v.y = fY;
    v.z = fZ;
    v.w = 0.0f;
}

inline bool NiPoint4::operator==(const NiPoint4 &pt) const {
    return DirectX::XMComparisonAllTrue(DirectX::XMVector4EqualR(pt, *this));
}

inline void NiPoint4::SetX(float fX) {
    v.x = fX;
}

inline void NiPoint4::SetY(float fY) {
    v.y = fY;
}

inline void NiPoint4::SetZ(float fZ) {
    v.z = fZ;
}

inline void NiPoint4::SetW(float fW) {
    v.w = fW;
}

inline float NiPoint4::X() const {
    return v.x;
}

inline float NiPoint4::Y() const {
    return v.y;
}

inline float NiPoint4::Z() const {
    return v.z;
}

inline float NiPoint4::W() const {
    return v.w;
}
