#pragma once
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkMatrix4d;
class hkQTransformd;
class hkQsTransformd;
class hkRotationd;
class hkSimdDouble64;
class hkTransformd;
namespace hkTrait { template <int T> struct TraitBool; }

class hkQsTransformd {
public:
    enum IdentityInitializer {
        IDENTITY,
    };
    enum ZeroInitializer {
        ZERO,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    bool set(const hkMatrix4d &);
    void set(const hkVector4d &, const hkQuaterniond &);
    void set(const hkVector4d &, const hkQuaterniond &, const hkVector4d &);
    void setIdentity();
    static const hkQsTransformd & getIdentity();
    const hkVector4d & getTranslation() const;
    void setTranslation(const hkVector4d &);
    const hkVector4d & getScale() const;
    void setScale(const hkVector4d &);
    const hkQuaterniond & getRotation() const;
    void setRotation(const hkRotationd &);
    void setRotation(const hkQuaterniond &);
    void setInterpolate4(const hkQsTransformd &, const hkQsTransformd &, const hkSimdDouble64 &);
    void setFromTransformNoScale(const hkTransformd &);
    void copyToTransformNoScale(hkTransformd &) const;
    void setFromTransform(const hkQTransformd &);
    void setFromTransform(const hkTransformd &);
    void copyToTransform(hkTransformd &) const;
    void setInverse(const hkQsTransformd &);
    void setMul(const hkQsTransformd &, const hkQsTransformd &);
    void setMulScaled(const hkQsTransformd &, const hkQsTransformd &);
    void setMulInverseMul(const hkQsTransformd &, const hkQsTransformd &);
    void setMulMulInverse(const hkQsTransformd &, const hkQsTransformd &);
    void setMulEq(const hkQsTransformd &);
    void get4x4ColumnMajor(double *) const;
    bool set4x4ColumnMajor(const double *);
    bool isOk(const double) const;
    bool isApproximatelyEqual(const hkQsTransformd &, double) const;
    unsigned int isScaleUniform() const;
    void setZero();
    void blendAddMul(const hkQsTransformd &);
    void blendAddMul(const hkQsTransformd &, const hkSimdDouble64 &);
    void blendWeight(const hkSimdDouble64 &);
    void blendNormalize();
    void blendNormalize(const hkSimdDouble64 &);
    void fastRenormalize();
    void fastRenormalize(const hkSimdDouble64 &);
    static void fastRenormalizeBatch(hkQsTransformd *, double, unsigned int);
    static void fastRenormalizeBatch(hkQsTransformd *, double *, unsigned int);
    static void fastRenormalizeQuaternionBatch(hkQsTransformd *, unsigned int);
    hkVector4d m_translation;  // 0x0
    hkQuaterniond m_rotation;  // 0x20
    hkVector4d m_scale;  // 0x40
};
