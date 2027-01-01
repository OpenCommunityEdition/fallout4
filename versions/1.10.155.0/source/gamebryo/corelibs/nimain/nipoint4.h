#pragma once
#include <xmmintrin.h>

class NiPoint3;
class NiPoint4;

class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x;  // 0x0
        float y;  // 0x4
        float z;  // 0x8
        float w;  // 0xc
    };
    NiPoint4(const NiPoint4 & arRhs);
    NiPoint4(__m128 arRhs);
    NiPoint4(const NiPoint3 & pt, float fW);
    NiPoint4(float fX, float fY, float fZ, float fW);
    NiPoint4();
    bool operator==(const NiPoint4 & pt) const;
    void MakeZero();
    void Set(const NiPoint3 &, float);
    void Set(float fX, float fY, float fZ, float fW);
    bool CloseEnough(const NiPoint4 & aptOther, float afDelta) const;
    void SetVector(float fX, float fY, float fZ);
    void SetVector(const NiPoint3 & pt);
    void SetX(float fX);
    void SetY(float fY);
    void SetZ(float fZ);
    void SetW(float fW);
    float X() const;
    float Y() const;
    float Z() const;
    float W() const;
    __m128 QXMVector() const;
    void SetXMVector(const __m128 & arVector);
    operator __m128() const;
    const NiPoint4 & operator=(const NiPoint4 & arRhs);
    const NiPoint4 & operator=(__m128 arRhs);
    float & operator[](unsigned int auiIndex);
    const float & operator[](unsigned int auiIndex) const;
    NiPoint4 operator+(const NiPoint4 &) const;
    NiPoint4 operator-(const NiPoint4 &) const;
    NiPoint4 operator*=(float);
    NiPoint4 operator-=(NiPoint4 &);
    NiPoint4 operator*(float) const;
    static void UnitizeVectors(NiPoint4 *, unsigned int, NiPoint3 *);
    static const NiPoint4 ZERO;
    union {
        NiPoint4::NiPoint4Struct v;  // 0x0
        float m_pt[4];  // 0x0
    };
};
