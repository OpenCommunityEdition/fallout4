#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkQsTransformf;
class hkQuaternionf;
class hkSimdFloat32;
class hkTransformf;
namespace hkTrait { template <int T> struct TraitBool; }

class hkTransformf {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    const float & operator()(int, int) const;
    float & operator()(int, int);
    void set(const hkRotationf & r, const hkVector4f & t);
    void set(const hkQuaternionf & r, const hkVector4f & t);
    void setIdentity();
    static const hkTransformf & getIdentity();
    bool isApproximatelyEqual(const hkTransformf &, float) const;
    unsigned int isApproximatelyEqualSimd(const hkTransformf &, const hkSimdFloat32 &) const;
    const hkVector4f & getTranslation() const;
    hkVector4f & getTranslation();
    void setTranslation(const hkVector4f & t);
    const hkRotationf & getRotation() const;
    hkRotationf & getRotation();
    void setRotation(const hkQuaternionf & rotation);
    void setRotation(const hkRotationf & rotation);
    void setInverse(const hkTransformf &);
    void _setInverse(const hkTransformf & t);
    void setMul(const hkQsTransformf &, const hkTransformf &);
    void setMul(const hkTransformf &, const hkTransformf &);
    void setMulInverseMul(const hkTransformf &, const hkTransformf &);
    void _setMulInverseMul(const hkTransformf & bTa, const hkTransformf & bTc);
    void setMulEq(const hkTransformf &);
    void get4x4ColumnMajor(double *) const;
    void get4x4ColumnMajor(float *) const;
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void setRows4(const hkVector4f & r0, const hkVector4f & r1, const hkVector4f & r2, const hkVector4f & r3);
    void setMulMulInverse(const hkTransformf &, const hkTransformf &);
    bool isOk() const;
    const hkVector4f & getColumn(int x) const;
    hkVector4f & getColumn(int x);
protected:
    hkRotationf m_rotation;  // 0x0
    hkVector4f m_translation;  // 0x30
};
