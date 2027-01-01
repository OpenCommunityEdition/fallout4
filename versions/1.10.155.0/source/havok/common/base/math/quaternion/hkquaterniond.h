#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQuaterniond;
class hkRotationd;
class hkSimdDouble64;

class hkQuaterniond {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQuaterniond);
    HK_DECLARE_POD_TYPE();
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkQuaterniond() {}
    hkQuaterniond(double ix, double iy, double iz, double r);
#endif
    void operator=(const hkQuaterniond &q);
    void set(const hkRotationd &);
    void set(const hkSimdDouble64 &x, const hkSimdDouble64 &y, const hkSimdDouble64 &z, const hkSimdDouble64 &w);
    void set(double x, double y, double z, double w);
    static const hkQuaterniond &getIdentity();
    void setIdentity();
    void setInverse(const hkQuaterniond &q);
    void setMul(const hkQuaterniond &q0, const hkQuaterniond &q1);
    void setMul(const hkSimdDouble64 &q0, const hkQuaterniond &q1);
    void addMul(const hkSimdDouble64 &, const hkQuaterniond &);
    void mul(const hkQuaterniond &q);
    void setMulInverse(const hkQuaterniond &q0, const hkQuaterniond &q1);
    void setInverseMul(const hkQuaterniond &, const hkQuaterniond &);
    void estimateAngleTo(const hkQuaterniond &to, hkVector4d &angleOut) const;
    void setAxisAngle(const hkVector4d &, const hkSimdDouble64 &);
    void setAxisAngle(const hkVector4d &, double);
    void setAxisAngle_Approximate(const hkVector4d &, const hkSimdDouble64 &);
    void setFromEulerAngles(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setFromEulerAngles(double, double, double);
    void setFromEulerAngles_Approximate(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void _setSlerp(const hkQuaterniond &, const hkQuaterniond &, const hkSimdDouble64 &);
    void _set(const hkRotationd &r);
    void removeAxisComponent(const hkVector4d &);
    void decomposeRestAxis(const hkVector4d &, hkQuaterniond &, hkSimdDouble64 &) const;
    void setSlerp(const hkQuaterniond &, const hkQuaterniond &, const hkSimdDouble64 &);
    void setBarycentric(const hkQuaterniond *, const hkVector4d &);
    void setReal(double r);
    double getReal() const;
    const hkSimdDouble64 getRealPart() const;
    void setRealPart(const hkSimdDouble64 &r);
    void setImag(const hkVector4d &i);
    const hkVector4d &getImag() const;
    double getAngle() const;
    hkSimdDouble64 getAngleSr() const;
    void getAxis(hkVector4d &) const;
    unsigned int hasValidAxis() const;
    const double &operator()(int i) const;
    unsigned int isOk(const double) const;
    void setClosest(const hkQuaterniond &q, const hkQuaterniond &qReference);
    void setFlippedRotation(const hkVector4d &);
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> void normalize();
    void normalize();
    void setAndNormalize(const hkRotationd &);
    hkVector4d m_vec;
};

#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/quaternion/hkquaterniond.inl"
