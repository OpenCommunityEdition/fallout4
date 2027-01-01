#pragma once
#include <xmmintrin.h>

class NiPoint3;
class NiPoint3A;
class NiStream;
class NiTransform;

class NiPoint3 {
public:
    NiPoint3(const NiPoint3 & arOther);
    NiPoint3(float fX, float fY, float fZ);
    NiPoint3();
    float & operator[](int i);
    const float & operator[](int i) const;
    NiPoint3 & operator=(const NiPoint3 & arOther);
    bool operator==(const NiPoint3 & pt) const;
    bool operator!=(const NiPoint3 & pt) const;
    NiPoint3A operator+(const NiPoint3A & pt) const;
    NiPoint3 operator+(const NiPoint3 & pt) const;
    NiPoint3 operator-() const;
    NiPoint3A operator-(const NiPoint3A & pt) const;
    NiPoint3 operator-(const NiPoint3 & pt) const;
    NiPoint3 operator*(float pt) const;
    float operator*(const NiPoint3 & pt) const;
    NiPoint3 operator/(float fScalar) const;
    static NiPoint3A ComponentProduct(const NiPoint3A & p0, const NiPoint3A & p1);
    static NiPoint3 ComponentProduct(const NiPoint3 & p0, const NiPoint3 & p1);
    NiPoint3 & operator+=(const NiPoint3 & pt);
    NiPoint3 & operator-=(const NiPoint3 & pt);
    NiPoint3 & operator*=(float fScalar);
    NiPoint3 & operator/=(float fScalar);
    float Length() const;
    float SqrLength() const;
    float XYLength() const;
    float SqrXYLength() const;
    bool ValidZAngle() const;
    void Unitize();
    bool IsOk() const;
    float GetZAngleFromVector() const;
    float GetUnclampedZAngleFromVector() const;
    void TransformPoint(const NiTransform & aTran, NiPoint3 & aTransformedPoint) const;
    bool CloseEnough(const NiPoint3 & aptOther, float afDelta) const;
    bool CloseEnoughXY(const NiPoint3 & aptOther, float afDelta) const;
    int LengthCheck(float afCompLength) const;
    int LengthCheck(const NiPoint3 & aPt2, float afCompLength) const;
    NiPoint3 UnitCross(const NiPoint3 & pt) const;
    NiPoint3 Perpendicular() const;
    float UnitizeGetLength();
    float Dot(const NiPoint3 & pt) const;
    float DotXY(const NiPoint3 & pt) const;
    NiPoint3 Cross(const NiPoint3 & pt) const;
    static void LoadBinary(NiStream & stream, NiPoint3 * pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream & stream);
    static void SaveBinary(NiStream & stream, const NiPoint3 * pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream & stream) const;
    static void _SDMInit();
    static void _SDMShutdown();
    static void UnitizeVectors(NiPoint3 * pkV, unsigned int uiNum, unsigned int uiStride);
    static void UnitizeVector(NiPoint3A & v);
    static void UnitizeVector(NiPoint3 & v);
    static float VectorLength(const NiPoint3A &);
    static float VectorLength(const NiPoint3 &);
    static void PointsEqualFloatTimesPoints(NiPoint3 * pkDst, float f, const NiPoint3 * pkSrc, unsigned int uiVerts);
    static void PointsPlusEqualFloatTimesPoints(NiPoint3 * pkDst, float f, const NiPoint3 * pkSrc, unsigned int uiVerts);
    static void WeightedPointsPlusWeightedPoints(NiPoint3 * pkDst, float fWeight, const NiPoint3 * pkSrc, unsigned int uiVerts);
protected:
    static unsigned int * InitSqrtTable();
public:
    static const NiPoint3 ZERO;
    static const NiPoint3 UNIT_X;
    static const NiPoint3 UNIT_Y;
    static const NiPoint3 UNIT_Z;
    static const NiPoint3 UNIT_ALL;
    static const NiPoint3 INFINITY_POINT3;
protected:
    static unsigned int * ms_pSqrtTable;
public:
    float x;  // 0x0
    float y;  // 0x4
    float z;  // 0x8
};

class NiPoint3A : public NiPoint3 {
    static __m128 NormalizeXM(const __m128 & aXM);
public:
    operator __m128() const;
    NiPoint3A(float fX, float fY, float fZ);
    NiPoint3A(const NiPoint3 & arRhs);
    NiPoint3A(const NiPoint3A & arRhs);
    NiPoint3A(const __m128 & arRhs);
    NiPoint3A();
    const NiPoint3A & operator=(const NiPoint3 & arRhs);
    const NiPoint3A & operator=(const __m128 & arRhs);
    const NiPoint3A & operator=(const NiPoint3A & arRhs);
    NiPoint3A operator+(const NiPoint3A & pt) const;
    NiPoint3A operator-() const;
    NiPoint3A operator-(const NiPoint3A & pt) const;
    NiPoint3A operator*(float fScalar) const;
    float operator*(const NiPoint3A & fScalar) const;
    NiPoint3A operator/(float fScalar) const;
    NiPoint3A & operator+=(const NiPoint3A & pt);
    NiPoint3A & operator-=(const NiPoint3A & pt);
    NiPoint3A & operator*=(float fScalar);
    NiPoint3A & operator/=(float fScalar);
    void Unitize();
    float UnitizeGetLength();
    NiPoint3A Cross(const NiPoint3A & pt) const;
    NiPoint3A UnitCross(const NiPoint3A & pt) const;
    float Length() const;
    float SqrLength() const;
    float Dot(const NiPoint3A & pt) const;
    bool CloseEnough(const NiPoint3A & aptOther, float afDelta) const;
};
