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
    void operator=(const hkQuaterniond &);
    void set(const hkRotationd &);
    void set(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void set(double, double, double, double);
    static const hkQuaterniond &getIdentity();
    void setIdentity();
    void setInverse(const hkQuaterniond &);
    void setMul(const hkQuaterniond &, const hkQuaterniond &);
    void setMul(const hkSimdDouble64 &, const hkQuaterniond &);
    void addMul(const hkSimdDouble64 &, const hkQuaterniond &);
    void mul(const hkQuaterniond &);
    void setMulInverse(const hkQuaterniond &, const hkQuaterniond &);
    void setInverseMul(const hkQuaterniond &, const hkQuaterniond &);
    void estimateAngleTo(const hkQuaterniond &, hkVector4d &) const;
    void setAxisAngle(const hkVector4d &, const hkSimdDouble64 &);
    void setAxisAngle(const hkVector4d &, double);
    void setAxisAngle_Approximate(const hkVector4d &, const hkSimdDouble64 &);
    void setFromEulerAngles(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setFromEulerAngles(double, double, double);
    void setFromEulerAngles_Approximate(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void _set(const hkRotationd &);
    void removeAxisComponent(const hkVector4d &);
    void decomposeRestAxis(const hkVector4d &, hkQuaterniond &, hkSimdDouble64 &) const;
    void setSlerp(const hkQuaterniond &, const hkQuaterniond &, const hkSimdDouble64 &);
    void _setSlerp(const hkQuaterniond &, const hkQuaterniond &, const hkSimdDouble64 &);
    void setBarycentric(const hkQuaterniond *, const hkVector4d &);
    void setReal(double);
    double getReal() const;
    const hkSimdDouble64 getRealPart() const;
    void setRealPart(const hkSimdDouble64 &);
    void setImag(const hkVector4d &);
    const hkVector4d &getImag() const;
    double getAngle() const;
    hkSimdDouble64 getAngleSr() const;
    void getAxis(hkVector4d &) const;
    unsigned int hasValidAxis() const;
    const double &operator()(int) const;
    unsigned int isOk(const double) const;
    void setClosest(const hkQuaterniond &, const hkQuaterniond &);
    void setFlippedRotation(const hkVector4d &);
    void normalize();
    void setAndNormalize(const hkRotationd &);
    hkVector4d m_vec;
};
