#pragma once

class NiPoint2;
class NiStream;

class NiPoint2 {
public:
    NiPoint2(float fX, float fY);
    NiPoint2();
    const float & operator[](int i) const;
    float & operator[](int i);
    bool operator==(const NiPoint2 & pt) const;
    bool operator!=(const NiPoint2 & pt) const;
    NiPoint2 operator+(const NiPoint2 & pt) const;
    NiPoint2 operator-() const;
    NiPoint2 operator-(const NiPoint2 & pt) const;
    NiPoint2 operator*(float pt) const;
    float operator*(const NiPoint2 & pt) const;
    NiPoint2 operator/(float fScalar) const;
    static NiPoint2 ComponentProduct(const NiPoint2 & p0, const NiPoint2 & p1);
    NiPoint2 & operator+=(const NiPoint2 & pt);
    NiPoint2 & operator-=(const NiPoint2 & pt);
    NiPoint2 & operator*=(float fScalar);
    NiPoint2 & operator/=(float);
    bool CloseEnough(const NiPoint2 & aptOther, float afDelta) const;
    float Length() const;
    float SqrLength() const;
    float Dot(const NiPoint2 & pt) const;
    float Unitize();
    static void LoadBinary(NiStream & stream, NiPoint2 * pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream & stream);
    static void SaveBinary(NiStream & stream, NiPoint2 * pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream & stream);
    static const NiPoint2 ZERO;
    static const NiPoint2 UNIT_X;
    static const NiPoint2 UNIT_Y;
    float x;  // 0x0
    float y;  // 0x4
};
