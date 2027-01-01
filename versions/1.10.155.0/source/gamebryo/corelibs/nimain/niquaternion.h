#pragma once
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include <math.h>

class NiStream;

class NiQuaternion {
public:
    NiQuaternion(float fAngle, const NiPoint3 &axis);
    NiQuaternion(float w, float x, float y, float z);
    NiQuaternion() {}
    void SetW(float w);
    void SetX(float x);
    void SetY(float y);
    void SetZ(float z);
    float GetW() const;
    float GetX() const;
    float GetY() const;
    float GetZ() const;
    void SetValues(float w, float x, float y, float z);
    void GetValues(float &, float &, float &, float &) const;
    NiQuaternion operator+(const NiQuaternion &q) const;
    NiQuaternion operator-() const;
    NiQuaternion operator-(const NiQuaternion &q) const;
    NiQuaternion operator*(float q) const;
    NiQuaternion operator*(const NiQuaternion &q) const;
    NiQuaternion &operator*=(float q);
    NiQuaternion &operator*=(const NiQuaternion &q);
    bool operator==(const NiQuaternion &q) const;
    bool operator!=(const NiQuaternion &q) const;
    void Slerp(float t, const NiQuaternion &p, const NiQuaternion &q);
    static float Dot(const NiQuaternion &p, const NiQuaternion &q);
    void FromAngleAxis(float angle, const NiPoint3 &axis);
    static NiQuaternion UnitInverse(const NiQuaternion &p);
    static NiQuaternion Exp(const NiQuaternion &q);
    static NiQuaternion Log(const NiQuaternion &q);
    static NiQuaternion Intermediate(const NiQuaternion &q0, const NiQuaternion &q1, const NiQuaternion &q2);
    void Squad(float t, const NiQuaternion &p, const NiQuaternion &a, const NiQuaternion &b, const NiQuaternion &q);
    void ToAngleAxis(float &angle, NiPoint3 &axis) const;
    void FromAngleAxisX(float fAngle);
    void FromAngleAxisY(float);
    void FromAngleAxisZ(float fAngle);
    void FromEulerAnglesXYZ(float afXAngle, float afYAngle, float afZAngle);
    void ToRotation(NiMatrix3 &rot) const;
    void FromRotation(const NiMatrix3 &rot);
    void Snap();
    static void LoadBinary(NiStream &, NiQuaternion *, unsigned int);
    void LoadBinary(NiStream &stream);
    static void SaveBinary(NiStream &, NiQuaternion *, unsigned int);
    void SaveBinary(NiStream &stream);
    void Normalize();
    void FastNormalize();
protected:
    static float ISqrt_approx_in_neighborhood(float s);
    static float Lerp(float v0, float v1, float fPerc);
    static float CounterWarp(float t, float fCos);
public:
    static const NiQuaternion IDENTITY;
    static const NiQuaternion ZERO;
    static const float ms_fEpsilon;
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
#ifdef BETAVERSION
public:
    bool isNormalized() const;
    char *GetViewerString(const char *pcPrefix) const;
#endif
};

#include "gamebryo/corelibs/nimain/niquaternion.inl"
