#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hktrait.h"

class hkVector2f;

class hkVector2f {
public:
    HK_DECLARE_POD_TYPE();
    float signedDistanceToLineTimesLength(const hkVector2f &, const hkVector2f &) const;
    unsigned int rightOfLine(const hkVector2f &, const hkVector2f &) const;
    unsigned int leftOfLine(const hkVector2f &, const hkVector2f &) const;
    unsigned int inCircumcircle(const hkVector2f &, const hkVector2f &, const hkVector2f &, float) const;
    unsigned int equals(const hkVector2f &) const;
    float dot(const hkVector2f &) const;
    void setMax(const hkVector2f &, const hkVector2f &);
    void setMin(const hkVector2f &, const hkVector2f &);
    void setAll(float);
    void load(const float *);
    void convertFromVector4(const hkVector4f &);
    void convertToVector4(hkVector4f &) const;
    void set(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void set(float, float);
    void setPerp(const hkVector2f &);
    void setAdd(const hkVector2f &, const hkVector2f &);
    void add(const hkVector2f &);
    void sub(const hkVector2f &);
    void setMul(const hkVector2f &, const hkVector2f &);
    void setMul(const hkVector2f &, float);
    void mul(float);
    void setAddMul(const hkVector2f &, const hkVector2f &, float);
    void addMul(float, const hkVector2f &);
    void addMul(const hkVector2f &, float);
    void addMul(const hkVector2f &, const hkVector2f &);
    void setSub(const hkVector2f &, const hkVector2f &);
    void setInterpolate(const hkVector2f &, const hkVector2f &, float);
    float distanceTo(const hkVector2f &) const;
    void setClosestPointOnSegmentToPoint(const hkVector2f &, const hkVector2f &, const hkVector2f &);
    void setProject(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void normalize();
    float normalizeWithLength();
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> float normalizeWithLength();
    float length() const;
    void setZero();
    unsigned int lexLess(const hkVector2f &);
    void setNeg(const hkVector2f &);
    static float cross(const hkVector2f &, const hkVector2f &);
    static void cross(const hkVector2f &, const hkVector2f &, hkVector4f &);
    float x;
    float y;
};

#include "havok/common/base/math/vector/hkvector2f.inl"
