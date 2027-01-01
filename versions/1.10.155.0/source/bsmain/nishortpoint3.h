#pragma once
#include "gamebryo/corelibs/nimain/nimath.h"

class NiNPShortPoint3;
class NiPoint3;
class NiShortPoint3;
class NiStream;

class NiShortPoint3 {
public:
    NiShortPoint3(const NiShortPoint3 &);
    NiShortPoint3(short, short, short);
    NiShortPoint3();
    float GetFloatX();
    float GetFloatY();
    float GetFloatZ();
    void SetFloatX(float);
    void SetFloatY(float);
    void SetFloatZ(float);
    short GetX();
    short GetY();
    short GetZ();
    void SetX(short);
    void SetY(short);
    void SetZ(short);
    NiPoint3 GetAsNiPoint3();
    short &operator[](int) const;
    NiShortPoint3 & operator=(const NiShortPoint3 &);
    bool operator==(const NiShortPoint3 &) const;
    bool operator!=(const NiShortPoint3 &) const;
    NiShortPoint3 operator+(const NiShortPoint3 &) const;
    NiShortPoint3 operator-() const;
    NiShortPoint3 operator-(const NiShortPoint3 &) const;
    NiShortPoint3 operator*(float) const;
    short operator*(const NiShortPoint3 &) const;
    NiShortPoint3 operator/(float) const;
    static NiShortPoint3 ComponentProduct(const NiShortPoint3 &, const NiShortPoint3 &);
    NiShortPoint3 & operator+=(const NiShortPoint3 &);
    NiShortPoint3 & operator-=(const NiShortPoint3 &);
    NiShortPoint3 & operator*=(float);
    NiShortPoint3 & operator/=(float);
    float Length() const;
    short SqrLength() const;
    short Dot(const NiShortPoint3 &) const;
    NiShortPoint3 Cross(const NiShortPoint3 &) const;
    static const NiShortPoint3 *GetZERO();
    static const NiShortPoint3 *GetUNIT_X();
    static const NiShortPoint3 *GetUNIT_Y();
    static const NiShortPoint3 *GetUNIT_Z();
    static const NiShortPoint3 *GetUNIT_ALL();
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
protected:
    short x;
    short y;
    short z;
#ifdef BETAVERSION
public:
    char *GetViewerString(const char *) const;
#endif
};

class NiNPShortPoint3 {
public:
    NiNPShortPoint3(const NiNPShortPoint3 &);
    NiNPShortPoint3(short asX, short asY, short asZ) : x(asX), y(asY), z(asZ) {}
    NiNPShortPoint3() {}
    short &operator[](int) const;
    NiNPShortPoint3 & operator=(const NiPoint3 & arPt);
    NiNPShortPoint3 & operator=(const NiNPShortPoint3 & arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }
    bool operator==(const NiPoint3 & arPt) const;
    bool operator==(const NiNPShortPoint3 & arPt) const { return x == arPt.x && y == arPt.y && z == arPt.z; }
    bool operator!=(const NiPoint3 &) const;
    bool operator!=(const NiNPShortPoint3 &) const;
    NiNPShortPoint3 operator+(const NiNPShortPoint3 &) const;
    NiNPShortPoint3 operator-() const;
    NiNPShortPoint3 operator-(const NiNPShortPoint3 &arPt) const { return NiNPShortPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiNPShortPoint3 operator*(float) const;
    short operator*(const NiNPShortPoint3 &) const;
    NiNPShortPoint3 operator/(float) const;
    static NiNPShortPoint3 ComponentProduct(const NiNPShortPoint3 &, const NiNPShortPoint3 &);
    NiNPShortPoint3 & operator+=(const NiNPShortPoint3 &);
    NiNPShortPoint3 & operator-=(const NiNPShortPoint3 &);
    NiNPShortPoint3 & operator*=(float);
    NiNPShortPoint3 & operator/=(float);
    float Length() const { return NiSqrt(static_cast<float>(x * x + y * y + z * z)); }
    short SqrLength() const;
    float XYLength() const { return NiSqrt(static_cast<float>(x * x + y * y)); }
    short SqrXYLength() const;
    short Dot(const NiNPShortPoint3 &) const;
    NiNPShortPoint3 Cross(const NiNPShortPoint3 &) const;
    float GetFloatX() const { return static_cast<float>(x); }
    float GetFloatY() const { return static_cast<float>(y); }
    float GetFloatZ() const { return static_cast<float>(z); }
    void SetFloatX(float afX) { x = static_cast<int>(afX); }
    void SetFloatY(float afY) { y = static_cast<int>(afY); }
    void SetFloatZ(float afZ) { z = static_cast<int>(afZ); }
    static const NiNPShortPoint3 &GetZERO() {
        static const NiNPShortPoint3 ZERO(0, 0, 0);
        return ZERO;
    }
    static const NiNPShortPoint3 &GetUNIT_X();
    static const NiNPShortPoint3 &GetUNIT_Y();
    static const NiNPShortPoint3 &GetUNIT_Z();
    static const NiNPShortPoint3 &GetUNIT_ALL();
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
    short x;
    short y;
    short z;
#ifdef BETAVERSION
public:
    char *GetViewerString(const char *) const;
#endif
};
