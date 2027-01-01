#pragma once
#include "gamebryo/corelibs/nimain/nistream.h"
#include <math.h>

class NiPoint2;
class NiStream;

class NiPoint2 {
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2() {}
    const float &operator[](int i) const { return (&x)[i]; }
    float &operator[](int i) { return (&x)[i]; }
    bool operator==(const NiPoint2 &pt) const;
    bool operator!=(const NiPoint2 &pt) const;
    NiPoint2 operator+(const NiPoint2 &pt) const;
    NiPoint2 operator-() const;
    NiPoint2 operator-(const NiPoint2 &pt) const;
    NiPoint2 operator*(float pt) const;
    float operator*(const NiPoint2 &pt) const { return pt.y * y + pt.x * x; }
    NiPoint2 operator/(float fScalar) const;
    static NiPoint2 ComponentProduct(const NiPoint2 &p0, const NiPoint2 &p1) { return NiPoint2(p0.x * p1.x, p0.y * p1.y); }
    NiPoint2 &operator+=(const NiPoint2 &pt) {
        x = pt.x + x;
        y = pt.y + y;
        return *this;
    }
    NiPoint2 &operator-=(const NiPoint2 &pt) {
        x = x - pt.x;
        y = y - pt.y;
        return *this;
    }
    NiPoint2 &operator*=(float fScalar);
    NiPoint2 &operator/=(float);
    bool CloseEnough(const NiPoint2 &aptOther, float afDelta) const { return fabs(x - aptOther.x) < afDelta && fabs(y - aptOther.y) < afDelta; }
    float Length() const;
    float SqrLength() const { return x * x + y * y; }
    float Dot(const NiPoint2 &pt) const { return pt.y * y + pt.x * x; }
    float Unitize();
    static void LoadBinary(NiStream &stream, NiPoint2 *pkValues, unsigned int uiNumValues);
    void LoadBinary(NiStream &stream);
    static void SaveBinary(NiStream &stream, NiPoint2 *pkValues, unsigned int uiNumValues);
    void SaveBinary(NiStream &stream);
    static const NiPoint2 ZERO;
    static const NiPoint2 UNIT_X;
    static const NiPoint2 UNIT_Y;
    float x;
    float y;
#ifdef BETAVERSION
public:
    char *GetViewerString(const char *pPrefix) const;
#endif
};

#include "gamebryo/corelibs/nimain/nipoint2.inl"
