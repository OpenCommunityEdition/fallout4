#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
namespace hkTrait { template <int T> struct TraitBool; }

class hkQuaternionf {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    void operator=(const hkQuaternionf & q);
    void set(const hkRotationf &);
    void set(const hkSimdFloat32 & x, const hkSimdFloat32 & y, const hkSimdFloat32 & z, const hkSimdFloat32 & w);
    void set(float x, float y, float z, float w);
    static const hkQuaternionf & getIdentity();
    void setIdentity();
    void setInverse(const hkQuaternionf & q);
    void setMul(const hkQuaternionf & q0, const hkQuaternionf & q1);
    void setMul(const hkSimdFloat32 & q0, const hkQuaternionf & q1);
    void addMul(const hkSimdFloat32 &, const hkQuaternionf &);
    void mul(const hkQuaternionf & q);
    void setMulInverse(const hkQuaternionf & q0, const hkQuaternionf & q1);
    void setInverseMul(const hkQuaternionf &, const hkQuaternionf &);
    void estimateAngleTo(const hkQuaternionf & to, hkVector4f & angleOut) const;
    void setAxisAngle(const hkVector4f &, const hkSimdFloat32 &);
    void setAxisAngle(const hkVector4f &, float);
    void setAxisAngle_Approximate(const hkVector4f &, const hkSimdFloat32 &);
    void setFromEulerAngles(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setFromEulerAngles(float, float, float);
    void setFromEulerAngles_Approximate(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void _set(const hkRotationf &);
    void removeAxisComponent(const hkVector4f &);
    void decomposeRestAxis(const hkVector4f &, hkQuaternionf &, hkSimdFloat32 &) const;
    void setSlerp(const hkQuaternionf &, const hkQuaternionf &, const hkSimdFloat32 &);
    void setBarycentric(const hkQuaternionf *, const hkVector4f &);
    void setReal(float);
    float getReal() const;
    const hkSimdFloat32 getRealPart() const;
    void setRealPart(const hkSimdFloat32 &);
    void setImag(const hkVector4f &);
    const hkVector4f & getImag() const;
    float getAngle() const;
    hkSimdFloat32 getAngleSr() const;
    void getAxis(hkVector4f &) const;
    unsigned int hasValidAxis() const;
    const float & operator()(int i) const;
    unsigned int isOk(const float) const;
    void setClosest(const hkQuaternionf & q, const hkQuaternionf & qReference);
    void setFlippedRotation(const hkVector4f &);
    void normalize();
    void setAndNormalize(const hkRotationf &);
    hkVector4f m_vec;  // 0x0
};
