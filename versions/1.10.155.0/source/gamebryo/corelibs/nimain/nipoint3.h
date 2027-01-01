#pragma once
#include "bscore/bstpoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include <directxmath.h>
#include <math.h>

class NiPoint3A;
class NiTransform;

class NiPoint3 {
public:
#ifdef BETAVERSION
    char *GetViewerString(const char *pPrefix) const;
#endif
    NiPoint3() {}
    NiPoint3(const NiPoint3 &arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3(float fX, float fY, float fZ);

    template <class T, class Ops>
    NiPoint3(const BSTPoint3<T, Ops> &arOther);
    template <class T, class Ops>
    operator BSTPoint3<T, Ops>();

    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }
    NiPoint3 &operator=(const NiPoint3 &arOther) {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
    bool operator==(const NiPoint3 &pt) const;
    bool operator!=(const NiPoint3 &pt) const { return !(*this == pt); }
    NiPoint3A operator+(const NiPoint3A &pt) const;
    NiPoint3 operator+(const NiPoint3 &pt) const;
    NiPoint3 operator-() const;
    NiPoint3A operator-(const NiPoint3A &pt) const;
    NiPoint3 operator-(const NiPoint3 &pt) const;
    NiPoint3 operator*(float fScalar) const;
    float operator*(const NiPoint3 &pt) const;
    NiPoint3 operator/(float fScalar) const;
    static NiPoint3A ComponentProduct(const NiPoint3A &p0, const NiPoint3A &p1);
    static NiPoint3 ComponentProduct(const NiPoint3 &p0, const NiPoint3 &p1);
    NiPoint3 &operator+=(const NiPoint3 &pt);
    NiPoint3 &operator-=(const NiPoint3 &pt);
    NiPoint3 &operator*=(float fScalar);
    NiPoint3 &operator/=(float fScalar);
    float Length() const;
    float SqrLength() const;
    float XYLength() const { return sqrtf(x * x + y * y); }
    float SqrXYLength() const { return x * x + y * y; }
    bool ValidZAngle() const { return x != 0.0f || y != 0.0f; }
    void Unitize();
    bool IsOk() const;
    float GetZAngleFromVector() const;
    float GetUnclampedZAngleFromVector() const;
    void TransformPoint(const NiTransform &aTran, NiPoint3 &aTransformedPoint) const;
    bool CloseEnough(const NiPoint3 &aptOther, float afDelta) const;
    bool CloseEnoughXY(const NiPoint3 &aptOther, float afDelta) const;
    int LengthCheck(float afCompLength) const;
    int LengthCheck(const NiPoint3 &aPt2, float afCompLength) const;
    NiPoint3 UnitCross(const NiPoint3 &pt) const;
    NiPoint3 Perpendicular() const;
    float UnitizeGetLength();
    float Dot(const NiPoint3 &pt) const;
    float DotXY(const NiPoint3 &pt) const;
    NiPoint3 Cross(const NiPoint3 &pt) const;
    static void LoadBinary(NiStream &stream, NiPoint3 *pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream &stream);
    static void SaveBinary(NiStream &stream, const NiPoint3 *pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream &stream) const;
    static void _SDMInit();
    static void _SDMShutdown();
    static void UnitizeVectors(NiPoint3 *pkV, unsigned int uiNum, unsigned int uiStride);
    static void UnitizeVector(NiPoint3A &v);
    static void UnitizeVector(NiPoint3 &v);
    static float VectorLength(const NiPoint3A &);
    static float VectorLength(const NiPoint3 &);
    static void PointsEqualFloatTimesPoints(NiPoint3 *pkDst, float f, const NiPoint3 *pkSrc, unsigned int uiVerts);
    static void PointsPlusEqualFloatTimesPoints(NiPoint3 *pkDst, float f, const NiPoint3 *pkSrc, unsigned int uiVerts);
    static void WeightedPointsPlusWeightedPoints(NiPoint3 *pkDst, float fWeight, const NiPoint3 *pkSrc, unsigned int uiVerts);
protected:
    static unsigned int *InitSqrtTable();
public:
    static const NiPoint3 ZERO;
    static const NiPoint3 UNIT_X;
    static const NiPoint3 UNIT_Y;
    static const NiPoint3 UNIT_Z;
    static const NiPoint3 UNIT_ALL;
    static const NiPoint3 INFINITY_POINT3;
protected:
    static unsigned int *ms_pSqrtTable;
public:
    float x;
    float y;
    float z;
};

// The same with room for a fourth component, which the vector instructions need.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
    // Zero if the length is zero or infinite.
    static __m128 NormalizeXM(const __m128 &aXM) {
        __m128 xmLength = DirectX::XMVectorSqrt(DirectX::XMVector3Dot(aXM, aXM));
        __m128 xmResult = _mm_div_ps(aXM, xmLength);
        xmResult = _mm_and_ps(xmResult, _mm_cmpneq_ps(xmLength, _mm_setzero_ps()));
        return _mm_and_ps(xmResult, _mm_cmpneq_ps(DirectX::g_XMInfinity, xmLength));
    }

public:
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3 &arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const NiPoint3A &arRhs) { _mm_store_ps(&x, arRhs); }
    NiPoint3A(const __m128 &arRhs) { _mm_store_ps(&x, arRhs); }
    NiPoint3A() {}
    const NiPoint3A &operator=(const NiPoint3 &arRhs) {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
    const NiPoint3A &operator=(const __m128 &arRhs) {
        _mm_store_ps(&x, arRhs);
        return *this;
    }
    const NiPoint3A &operator=(const NiPoint3A &arRhs) {
        _mm_store_ps(&x, arRhs);
        return *this;
    }
    NiPoint3A operator+(const NiPoint3A &pt) const { return DirectX::XMVectorAdd(*this, pt); }
    NiPoint3A operator-() const { return DirectX::XMVectorNegate(*this); }
    NiPoint3A operator-(const NiPoint3A &pt) const { return DirectX::XMVectorSubtract(*this, pt); }
    NiPoint3A operator*(float fScalar) const { return DirectX::XMVectorScale(*this, fScalar); }
    float operator*(const NiPoint3A &pt) const { return DirectX::XMVectorGetX(DirectX::XMVector3Dot(*this, pt)); }
    NiPoint3A operator/(float fScalar) const {
        return DirectX::XMVectorMultiply(*this, DirectX::XMVectorReciprocal(DirectX::XMVectorReplicate(fScalar)));
    }
    NiPoint3A &operator+=(const NiPoint3A &pt) {
        *this = DirectX::XMVectorAdd(*this, pt);
        return *this;
    }
    NiPoint3A &operator-=(const NiPoint3A &pt) {
        *this = DirectX::XMVectorSubtract(*this, pt);
        return *this;
    }
    NiPoint3A &operator*=(float fScalar) {
        *this = DirectX::XMVectorScale(*this, fScalar);
        return *this;
    }
    NiPoint3A &operator/=(float fScalar) {
        *this = DirectX::XMVectorMultiply(*this, DirectX::XMVectorReciprocal(DirectX::XMVectorReplicate(fScalar)));
        return *this;
    }

    void Unitize() { *this = NormalizeXM(*this); }
    float UnitizeGetLength() {
        __m128 v3 = DirectX::g_XMInfinity;
        __m128 v0 = *this;
        __m128 v1 = DirectX::XMVector3Dot(v0, v0);
        v1 = DirectX::XMVectorSqrt(v1);
        __m128 v2 = DirectX::XMVectorNotEqual(v1, DirectX::XMVectorZero());
        v3 = DirectX::XMVectorNotEqual(v3, v1);
        v0 = DirectX::XMVectorDivide(v0, v1);
        v0 = DirectX::XMVectorAndInt(v0, v2);
        v0 = DirectX::XMVectorAndInt(v0, v3);
        *this = v0;
        v1 = DirectX::XMVectorAndInt(v1, v3);
        return DirectX::XMVectorGetX(v1);
    }
    
    NiPoint3A Cross(const NiPoint3A &pt) const { return DirectX::XMVector3Cross(*this, pt); }
    NiPoint3A UnitCross(const NiPoint3A &pt) const { return NormalizeXM(DirectX::XMVector3Cross(*this, pt)); }

    float Length() const {
        __m128 xmLength = DirectX::XMVector3Length(*this);
        return DirectX::XMVectorGetX(_mm_and_ps(_mm_cmpneq_ps(DirectX::g_XMInfinity, xmLength), xmLength));
    }
    float SqrLength() const { return DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(*this)); }
    float Dot(const NiPoint3A &pt) const { return DirectX::XMVectorGetX(DirectX::XMVector3Dot(*this, pt)); }

    bool CloseEnough(const NiPoint3A &aptOther, float afDelta) const {
        return DirectX::XMVector3NearEqual(*this, aptOther, DirectX::XMVectorReplicate(afDelta));
    }
};

inline void NiPoint3::UnitizeVector(NiPoint3A &v) {
    __m128 xmResult = DirectX::XMVector3NormalizeEst(v);
    v = _mm_and_ps(_mm_cmpneq_ps(DirectX::g_XMQNaN, xmResult), xmResult);
}

inline NiPoint3A NiPoint3::ComponentProduct(const NiPoint3A &p0, const NiPoint3A &p1) {
    return DirectX::XMVectorMultiply(p0, p1);
}

inline NiPoint3A operator*(float fScalar, const NiPoint3A &pt) {
    return DirectX::XMVectorScale(pt, fScalar);
}

inline NiPoint3A NiPoint3::operator+(const NiPoint3A &pt) const {
    return NiPoint3A(x + pt.x, y + pt.y, z + pt.z);
}

inline NiPoint3A NiPoint3::operator-(const NiPoint3A &pt) const {
    return NiPoint3A(x - pt.x, y - pt.y, z - pt.z);
}

inline NiPoint3::NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

template <class T, class Ops>
inline NiPoint3::NiPoint3(const BSTPoint3<T, Ops> &arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

template <class T, class Ops>
inline NiPoint3::operator BSTPoint3<T, Ops>() {
    return BSTPoint3<T, Ops>(x, y, z);
}

inline bool NiPoint3::operator==(const NiPoint3 &pt) const {
    return x == pt.x && y == pt.y && z == pt.z;
}

inline NiPoint3 NiPoint3::operator+(const NiPoint3 &pt) const {
    return NiPoint3(x + pt.x, y + pt.y, z + pt.z);
}

inline NiPoint3 NiPoint3::operator-(const NiPoint3 &pt) const {
    return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
}

inline float NiPoint3::operator*(const NiPoint3 &pt) const {
    return x * pt.x + y * pt.y + z * pt.z;
}

inline NiPoint3 NiPoint3::operator*(float fScalar) const {
    return NiPoint3(fScalar * x, fScalar * y, fScalar * z);
}

inline NiPoint3 NiPoint3::operator/(float fScalar) const {
    float fInvScalar = 1.0f / fScalar;
    return NiPoint3(fInvScalar * x, fInvScalar * y, fInvScalar * z);
}

inline NiPoint3 NiPoint3::operator-() const {
    return NiPoint3(-x, -y, -z);
}

inline NiPoint3 operator*(float fScalar, const NiPoint3 &pt) {
    return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
}

inline NiPoint3 &NiPoint3::operator+=(const NiPoint3 &pt) {
    x += pt.x;
    y += pt.y;
    z += pt.z;
    return *this;
}

inline NiPoint3 &NiPoint3::operator-=(const NiPoint3 &pt) {
    x -= pt.x;
    y -= pt.y;
    z -= pt.z;
    return *this;
}

inline NiPoint3 &NiPoint3::operator*=(float fScalar) {
    x *= fScalar;
    y *= fScalar;
    z *= fScalar;
    return *this;
}

inline NiPoint3 &NiPoint3::operator/=(float fScalar) {
    float fInvScalar = 1.0f / fScalar;
    x *= fInvScalar;
    y *= fInvScalar;
    z *= fInvScalar;
    return *this;
}

inline NiPoint3 NiPoint3::ComponentProduct(const NiPoint3 &p0, const NiPoint3 &p1) {
    return NiPoint3(p0.x * p1.x, p0.y * p1.y, p0.z * p1.z);
}

inline float NiPoint3::Length() const {
    return sqrtf(x * x + y * y + z * z);
}

inline float NiPoint3::SqrLength() const {
    return x * x + y * y + z * z;
}

inline float NiPoint3::Dot(const NiPoint3 &pt) const {
    return x * pt.x + y * pt.y + z * pt.z;
}

inline float NiPoint3::DotXY(const NiPoint3 &pt) const {
    return x * pt.x + y * pt.y;
}

inline void NiPoint3::Unitize() {
    float fLength = Length();
    if (fLength > 1e-06f) {
        *this /= fLength;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
}

inline float NiPoint3::UnitizeGetLength() {
    float fLength = Length();
    if (fLength > 1e-06f) {
        *this /= fLength;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        fLength = 0.0f;
    }
    return fLength;
}

inline NiPoint3 NiPoint3::Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
}

inline NiPoint3 NiPoint3::UnitCross(const NiPoint3 &pt) const {
    NiPoint3 cross(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    float fLength = cross.Length();
    if (fLength > 1e-06f)
        return cross / fLength;
    return NiPoint3(0.0f, 0.0f, 0.0f);
}

inline void NiPoint3::UnitizeVector(NiPoint3 &v) {
    // The square root comes from a table: the upper bits of the mantissa and the lowest of the exponent are the index.
    float fLength = v.x * v.x + v.y * v.y + v.z * v.z;
    unsigned int &uiBits = (unsigned int &)fLength;
    if (uiBits == 0) {
        fLength = 0.0f;
    } else {
        short sExponent = (short)((uiBits >> 23) - 127);
        uiBits &= 0x7fffff;
        if (sExponent & 1)
            uiBits |= 0x800000;
        sExponent >>= 1;
        uiBits = ms_pSqrtTable[uiBits >> 16] | ((sExponent + 127) << 23);
        fLength = 1.0f / fLength;
    }
    v.x *= fLength;
    v.y *= fLength;
    v.z *= fLength;
}

inline void NiPoint3::LoadBinary(NiStream &stream, NiPoint3 *pkValues, unsigned int uiNumValues) {
    NiStreamLoadBinary(stream, (float *)pkValues, 3 * uiNumValues);
}

inline void NiPoint3::SaveBinary(NiStream &stream, const NiPoint3 *pkValues, unsigned int uiNumValues) {
    NiStreamSaveBinary(stream, (const float *)pkValues, 3 * uiNumValues);
}

inline bool NiPoint3::CloseEnough(const NiPoint3 &aptOther, float afDelta) const {
    return fabsf(x - aptOther.x) < afDelta && fabsf(y - aptOther.y) < afDelta && fabsf(z - aptOther.z) < afDelta;
}

inline bool NiPoint3::CloseEnoughXY(const NiPoint3 &aptOther, float afDelta) const {
    return fabsf(x - aptOther.x) < afDelta && fabsf(y - aptOther.y) < afDelta;
}

// -1, 0 or 1: shorter than afCompLength, as long or longer.
inline int NiPoint3::LengthCheck(const NiPoint3 &aPt2, float afCompLength) const {
    float fSqrLength = (*this - aPt2).SqrLength();
    float fSqrCompLength = afCompLength * afCompLength;
    if (fSqrLength < fSqrCompLength)
        return -1;
    return fSqrLength > fSqrCompLength;
}

inline int NiPoint3::LengthCheck(float afCompLength) const {
    float fSqrLength = SqrLength();
    float fSqrCompLength = afCompLength * afCompLength;
    if (fSqrLength < fSqrCompLength)
        return -1;
    return fSqrLength > fSqrCompLength;
}
