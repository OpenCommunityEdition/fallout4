#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;

class hkQuaternionf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQuaternionf);
    HK_DECLARE_POD_TYPE();
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkQuaternionf() {}
    hkQuaternionf(float ix, float iy, float iz, float r);
#endif
    void operator=(const hkQuaternionf &q);
    void set(const hkRotationf &);
    void set(const hkSimdFloat32 &x, const hkSimdFloat32 &y, const hkSimdFloat32 &z, const hkSimdFloat32 &w);
    void set(float x, float y, float z, float w);
    static const hkQuaternionf &getIdentity();
    void setIdentity();
    void setInverse(const hkQuaternionf &q);
    void setMul(const hkQuaternionf &q0, const hkQuaternionf &q1);
    void setMul(const hkSimdFloat32 &q0, const hkQuaternionf &q1);
    void addMul(const hkSimdFloat32 &, const hkQuaternionf &);
    void mul(const hkQuaternionf &q);
    void setMulInverse(const hkQuaternionf &q0, const hkQuaternionf &q1);
    void setInverseMul(const hkQuaternionf &, const hkQuaternionf &);
    void estimateAngleTo(const hkQuaternionf &to, hkVector4f &angleOut) const;
    void setAxisAngle(const hkVector4f &, const hkSimdFloat32 &);
    void setAxisAngle(const hkVector4f &, float);
    void setAxisAngle_Approximate(const hkVector4f &, const hkSimdFloat32 &);
    void setFromEulerAngles(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setFromEulerAngles(float, float, float);
    void setFromEulerAngles_Approximate(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void _set(const hkRotationf &r);
    void removeAxisComponent(const hkVector4f &);
    void decomposeRestAxis(const hkVector4f &, hkQuaternionf &, hkSimdFloat32 &) const;
    void setSlerp(const hkQuaternionf &, const hkQuaternionf &, const hkSimdFloat32 &);
    void setBarycentric(const hkQuaternionf *, const hkVector4f &);
    void setReal(float r);
    float getReal() const;
    const hkSimdFloat32 getRealPart() const;
    void setRealPart(const hkSimdFloat32 &r);
    void setImag(const hkVector4f &i);
    const hkVector4f &getImag() const;
    float getAngle() const;
    hkSimdFloat32 getAngleSr() const;
    void getAxis(hkVector4f &) const;
    unsigned int hasValidAxis() const;
    const float &operator()(int i) const;
    unsigned int isOk(const float) const;
    void setClosest(const hkQuaternionf &q, const hkQuaternionf &qReference);
    void setFlippedRotation(const hkVector4f &);
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> void normalize();
    void normalize();
    void setAndNormalize(const hkRotationf &);
    hkVector4f m_vec;
};

#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.inl"
