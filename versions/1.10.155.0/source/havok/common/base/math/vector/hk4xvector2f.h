#pragma once
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hk4xVector2f;

class hk4xVector2f {
public:
    static void dotPerpendicular(const hk4xVector2f &a, const hk4xVector2f &b, hkVector4f &dotOut);
    static void dot(const hk4xVector2f &a, const hk4xVector2f &b, hkVector4f &dotOut);
    void setAddMul(const hk4xVector2f &a, const hk4xVector2f &b, const hkVector4f &t);
    void setMul(const hk4xVector2f &a, const hkVector4f &t);
    void set(const hkVector4f &uAxis, const hkVector4f &vAxis, const hkVector4f &v0, const hkVector4f &v1, const hkVector4f &v2, const hkVector4f &v3);
    void set(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void set(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void transform(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    template <hkVectorPermutation::Permutation P> void setPermutation(const hk4xVector2f &a);
    template <int M> void setSelect(const hk4xVector2f &a0, const hk4xVector2f &b0);
    void setSelect(const hkVector4fComparison &cmp, const hk4xVector2f &a0, const hk4xVector2f &b0);
    static void getFromArray(const hk4xVector2f *, unsigned int, hkSimdFloat32 &, hkSimdFloat32 &);
    static hk4xVector2f getFromArray2D(const hk4xVector2f *, unsigned int);
    void setSub(const hk4xVector2f &a0, const hk4xVector2f &b0);
    void setDiv(const hk4xVector2f &, const hk4xVector2f &);
    hkVector4f m_x;
    hkVector4f m_y;
};

#include "havok/common/base/math/vector/hk4xvector2f.inl"
