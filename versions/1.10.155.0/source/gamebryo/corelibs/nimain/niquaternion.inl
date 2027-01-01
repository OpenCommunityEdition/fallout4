inline NiQuaternion NiQuaternion::operator*(float c) const {
    return NiQuaternion(c * m_fW, c * m_fX, c * m_fY, c * m_fZ);
}

inline NiQuaternion operator*(float c, const NiQuaternion &q) {
    return NiQuaternion(c * q.m_fW, c * q.m_fX, c * q.m_fY, c * q.m_fZ);
}

inline NiQuaternion &NiQuaternion::operator*=(float c) {
    m_fW *= c;
    m_fX *= c;
    m_fY *= c;
    m_fZ *= c;
    return *this;
}

inline NiQuaternion NiQuaternion::operator*(const NiQuaternion &q) const {
    NiQuaternion kResult = *this;
    return kResult *= q;
}

inline NiQuaternion &NiQuaternion::operator*=(const NiQuaternion &q) {
    float fW = m_fW * q.m_fW - m_fX * q.m_fX - m_fY * q.m_fY - m_fZ * q.m_fZ;
    float fX = m_fW * q.m_fX + m_fX * q.m_fW + m_fY * q.m_fZ - m_fZ * q.m_fY;
    float fY = m_fW * q.m_fY + m_fY * q.m_fW + m_fZ * q.m_fX - m_fX * q.m_fZ;
    float fZ = m_fW * q.m_fZ + m_fZ * q.m_fW + m_fX * q.m_fY - m_fY * q.m_fX;
    m_fW = fW;
    m_fX = fX;
    m_fY = fY;
    m_fZ = fZ;
    return *this;
}

inline void NiQuaternion::SetW(float w) {
    m_fW = w;
}

inline void NiQuaternion::SetX(float x) {
    m_fX = x;
}

inline void NiQuaternion::SetY(float y) {
    m_fY = y;
}

inline void NiQuaternion::SetZ(float z) {
    m_fZ = z;
}

inline float NiQuaternion::GetW() const {
    return m_fW;
}

inline float NiQuaternion::GetX() const {
    return m_fX;
}

inline float NiQuaternion::GetY() const {
    return m_fY;
}

inline float NiQuaternion::GetZ() const {
    return m_fZ;
}

inline void NiQuaternion::SetValues(float w, float x, float y, float z) {
    m_fW = w;
    m_fX = x;
    m_fY = y;
    m_fZ = z;
}

inline bool NiQuaternion::operator==(const NiQuaternion &q) const {
    return m_fW == q.m_fW && m_fX == q.m_fX && m_fY == q.m_fY && m_fZ == q.m_fZ;
}

inline bool NiQuaternion::operator!=(const NiQuaternion &q) const {
    return m_fW != q.m_fW || m_fX != q.m_fX || m_fY != q.m_fY || m_fZ != q.m_fZ;
}

inline void NiQuaternion::ToRotation(NiMatrix3 &rot) const {
    float tx = 2.0f * m_fX;
    float ty = 2.0f * m_fY;
    float tz = 2.0f * m_fZ;
    float twx = tx * m_fW;
    float twy = ty * m_fW;
    float twz = tz * m_fW;
    float txx = tx * m_fX;
    float txy = ty * m_fX;
    float txz = tz * m_fX;
    float tyy = ty * m_fY;
    float tyz = tz * m_fY;
    float tzz = tz * m_fZ;

    rot.SetCol(0, 1.0f - (tyy + tzz), txy + twz, txz - twy);
    rot.SetCol(1, txy - twz, 1.0f - (txx + tzz), tyz + twx);
    rot.SetCol(2, txz + twy, tyz - twx, 1.0f - (txx + tyy));
    rot.Verify();
}

inline float NiQuaternion::Dot(const NiQuaternion &p, const NiQuaternion &q) {
    return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
}

inline void NiQuaternion::FromAngleAxisX(float fAngle) {
    float fHalfAngle = 0.5f * fAngle;
    m_fX = sinf(fHalfAngle);
    m_fW = cosf(fHalfAngle);
    m_fY = 0.0f;
    m_fZ = 0.0f;
}

inline void NiQuaternion::FromAngleAxisZ(float fAngle) {
    float fHalfAngle = 0.5f * fAngle;
    m_fZ = sinf(fHalfAngle);
    m_fW = cosf(fHalfAngle);
    m_fX = 0.0f;
    m_fY = 0.0f;
}

// An inverse square root for numbers near 1, as the squared length of a quaternion that was interpolated: the tangent at ISQRT_NEIGHBORHOOD.
static const float ISQRT_NEIGHBORHOOD = 0.959066f;
static const float ISQRT_SCALE = 1.000311f;
static const float ISQRT_ADDITIVE_CONSTANT = ISQRT_SCALE / sqrtf(ISQRT_NEIGHBORHOOD);
static const float ISQRT_FACTOR = ISQRT_SCALE * (-0.5f / (ISQRT_NEIGHBORHOOD * sqrtf(ISQRT_NEIGHBORHOOD)));

inline float NiQuaternion::ISqrt_approx_in_neighborhood(float s) {
    return ISQRT_ADDITIVE_CONSTANT + (s - ISQRT_NEIGHBORHOOD) * ISQRT_FACTOR;
}

inline void NiQuaternion::Normalize() {
    float fLength = sqrtf(Dot(*this, *this));
    *this *= 1.0f / fLength;
}

inline void NiQuaternion::FastNormalize() {
    float s = m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ + m_fW * m_fW;
    float k = ISqrt_approx_in_neighborhood(s);

    if (s <= 0.91521198f) {
        k *= ISqrt_approx_in_neighborhood(k * k * s);
        if (s <= 0.65211970f)
            k *= ISqrt_approx_in_neighborhood(k * k * s);
    }

    m_fX *= k;
    m_fY *= k;
    m_fZ *= k;
    m_fW *= k;
}
