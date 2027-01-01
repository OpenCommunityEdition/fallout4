#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix4d;
class hkQTransformd;
class hkQsTransformd;
class hkRotationd;
class hkSimdDouble64;
class hkTransformd;

class hkQsTransformd {
public:
    enum IdentityInitializer {
        IDENTITY,
    };
    enum ZeroInitializer {
        ZERO,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQsTransformd);
    HK_DECLARE_POD_TYPE();
    hkQsTransformd() {}
    hkQsTransformd(const hkQsTransformd &other);
    hkQsTransformd(IdentityInitializer);
    hkQsTransformd(ZeroInitializer);
    hkQsTransformd(const hkVector4d &translation, const hkQuaterniond &rotation, const hkVector4d &scale);
    hkQsTransformd(const hkVector4d &translation, const hkQuaterniond &rotation);
    bool set(const hkMatrix4d &);
    void set(const hkVector4d &translation, const hkQuaterniond &rotation);
    void set(const hkVector4d &translation, const hkQuaterniond &rotation, const hkVector4d &scale);
    void setIdentity();
    static const hkQsTransformd &getIdentity();
    const hkVector4d &getTranslation() const;
    void setTranslation(const hkVector4d &t);
    const hkVector4d &getScale() const;
    void setScale(const hkVector4d &s);
    const hkQuaterniond &getRotation() const;
    void setRotation(const hkRotationd &rotation);
    void setRotation(const hkQuaterniond &rotation);
    void setInterpolate4(const hkQsTransformd &, const hkQsTransformd &, const hkSimdDouble64 &);
    void setFromTransformNoScale(const hkTransformd &);
    void copyToTransformNoScale(hkTransformd &) const;
    void setFromTransform(const hkQTransformd &);
    void setFromTransform(const hkTransformd &);
    void copyToTransform(hkTransformd &) const;
    void setInverse(const hkQsTransformd &t);
    void setMul(const hkQsTransformd &aTb, const hkQsTransformd &bTc);
    void setMulScaled(const hkQsTransformd &, const hkQsTransformd &);
    void setMulInverseMul(const hkQsTransformd &a, const hkQsTransformd &b);
    void setMulMulInverse(const hkQsTransformd &a, const hkQsTransformd &b);
    void setMulEq(const hkQsTransformd &);
    void get4x4ColumnMajor(double *) const;
    bool set4x4ColumnMajor(const double *);
    bool isOk(const double) const;
    bool isApproximatelyEqual(const hkQsTransformd &, double) const;
    unsigned int isScaleUniform() const;
    void setZero();
    void blendAddMul(const hkQsTransformd &);
    void blendAddMul(const hkQsTransformd &other, const hkSimdDouble64 &weight);
    void blendWeight(const hkSimdDouble64 &weight);
    void blendNormalize();
    void blendNormalize(const hkSimdDouble64 &);
    void fastRenormalize();
    void fastRenormalize(const hkSimdDouble64 &);
    static void fastRenormalizeBatch(hkQsTransformd *, double, unsigned int);
    static void fastRenormalizeBatch(hkQsTransformd *, double *, unsigned int);
    static void fastRenormalizeQuaternionBatch(hkQsTransformd *, unsigned int);
    hkVector4d m_translation;
    hkQuaterniond m_rotation;
    hkVector4d m_scale;
};

#include "havok/common/base/math/qstransform/hkqstransformd.inl"
