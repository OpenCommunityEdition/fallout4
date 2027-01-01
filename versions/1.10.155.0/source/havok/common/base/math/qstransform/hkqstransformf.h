#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix4f;
class hkQTransformf;
class hkQsTransformf;
class hkRotationf;
class hkSimdFloat32;
class hkTransformf;

class hkQsTransformf {
public:
    enum IdentityInitializer {
        IDENTITY,
    };
    enum ZeroInitializer {
        ZERO,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQsTransformf);
    HK_DECLARE_POD_TYPE();
    hkQsTransformf() {}
    hkQsTransformf(const hkQsTransformf &other);
    hkQsTransformf(IdentityInitializer);
    hkQsTransformf(ZeroInitializer);
    hkQsTransformf(const hkVector4f &translation, const hkQuaternionf &rotation, const hkVector4f &scale);
    hkQsTransformf(const hkVector4f &translation, const hkQuaternionf &rotation);
    bool set(const hkMatrix4f &);
    void set(const hkVector4f &translation, const hkQuaternionf &rotation);
    void set(const hkVector4f &translation, const hkQuaternionf &rotation, const hkVector4f &scale);
    void setIdentity();
    static const hkQsTransformf &getIdentity();
    const hkVector4f &getTranslation() const;
    void setTranslation(const hkVector4f &t);
    const hkVector4f &getScale() const;
    void setScale(const hkVector4f &s);
    const hkQuaternionf &getRotation() const;
    void setRotation(const hkRotationf &rotation);
    void setRotation(const hkQuaternionf &rotation);
    void setInterpolate4(const hkQsTransformf &, const hkQsTransformf &, const hkSimdFloat32 &);
    void setFromTransformNoScale(const hkTransformf &);
    void copyToTransformNoScale(hkTransformf &) const;
    void setFromTransform(const hkQTransformf &);
    void setFromTransform(const hkTransformf &);
    void copyToTransform(hkTransformf &) const;
    void setInverse(const hkQsTransformf &t);
    void setMul(const hkQsTransformf &aTb, const hkQsTransformf &bTc);
    void setMulScaled(const hkQsTransformf &, const hkQsTransformf &);
    void setMulInverseMul(const hkQsTransformf &a, const hkQsTransformf &b);
    void setMulMulInverse(const hkQsTransformf &a, const hkQsTransformf &b);
    void setMulEq(const hkQsTransformf &);
    void get4x4ColumnMajor(float *) const;
    bool set4x4ColumnMajor(const float *);
    bool isOk(const float) const;
    bool isApproximatelyEqual(const hkQsTransformf &, float) const;
    unsigned int isScaleUniform() const;
    void setZero();
    void blendAddMul(const hkQsTransformf &);
    void blendAddMul(const hkQsTransformf &other, const hkSimdFloat32 &weight);
    void blendWeight(const hkSimdFloat32 &weight);
    void blendNormalize();
    void blendNormalize(const hkSimdFloat32 &);
    void fastRenormalize();
    void fastRenormalize(const hkSimdFloat32 &);
    static void fastRenormalizeBatch(hkQsTransformf *, float, unsigned int);
    static void fastRenormalizeBatch(hkQsTransformf *, float *, unsigned int);
    static void fastRenormalizeQuaternionBatch(hkQsTransformf *, unsigned int);
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

#include "havok/common/base/math/qstransform/hkqstransformf.inl"
