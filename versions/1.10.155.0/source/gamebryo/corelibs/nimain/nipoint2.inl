inline bool NiPoint2::operator==(const NiPoint2 &pt) const {
    return x == pt.x && y == pt.y;
}

inline bool NiPoint2::operator!=(const NiPoint2 &pt) const {
    return !(*this == pt);
}

inline NiPoint2 NiPoint2::operator+(const NiPoint2 &pt) const {
    NiPoint2 kResult = *this;
    kResult += pt;
    return kResult;
}

inline NiPoint2 NiPoint2::operator-(const NiPoint2 &pt) const {
    NiPoint2 kResult = *this;
    kResult -= pt;
    return kResult;
}

inline NiPoint2 NiPoint2::operator-() const {
    return NiPoint2(-x, -y);
}

inline NiPoint2 NiPoint2::operator*(float fScalar) const {
    NiPoint2 kResult = *this;
    kResult *= fScalar;
    return kResult;
}

inline NiPoint2 NiPoint2::operator/(float fScalar) const {
    NiPoint2 kResult = *this;
    kResult /= fScalar;
    return kResult;
}

inline NiPoint2 &NiPoint2::operator*=(float fScalar) {
    x *= fScalar;
    y *= fScalar;
    return *this;
}

inline NiPoint2 &NiPoint2::operator/=(float fScalar) {
    return *this *= 1.0f / fScalar;
}

inline float NiPoint2::Length() const {
    return sqrtf(x * x + y * y);
}

inline float NiPoint2::Unitize() {
    float fLength = Length();

    if (fLength > 1e-06f) {
        float fInvLength = 1.0f / fLength;
        x *= fInvLength;
        y *= fInvLength;
    } else {
        x = 0.0f;
        y = 0.0f;
        fLength = 0.0f;
    }

    return fLength;
}

inline void NiPoint2::LoadBinary(NiStream &stream, NiPoint2 *pkValues, unsigned int uiNumValues) {
    NiStreamLoadBinary(stream, (float *)pkValues, uiNumValues * 2);
}

inline void NiPoint2::SaveBinary(NiStream &stream, NiPoint2 *pkValues, unsigned int uiNumValues) {
    NiStreamSaveBinary(stream, (float *)pkValues, uiNumValues * 2);
}
