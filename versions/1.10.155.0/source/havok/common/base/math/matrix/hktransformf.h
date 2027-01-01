#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQsTransformf;
class hkQuaternionf;
class hkSimdFloat32;
class hkTransformf;

class hkTransformf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTransformf);
    HK_DECLARE_POD_TYPE();
    const float &operator()(int, int) const;
    float &operator()(int, int);
    void set(const hkRotationf &r, const hkVector4f &t);
    void set(const hkQuaternionf &r, const hkVector4f &t);
    void setIdentity();
    static const hkTransformf &getIdentity();
    bool isApproximatelyEqual(const hkTransformf &, float) const;
    unsigned int isApproximatelyEqualSimd(const hkTransformf &, const hkSimdFloat32 &) const;
    const hkVector4f &getTranslation() const;
    hkVector4f &getTranslation();
    void setTranslation(const hkVector4f &t);
    const hkRotationf &getRotation() const;
    hkRotationf &getRotation();
    void setRotation(const hkQuaternionf &rotation);
    void setRotation(const hkRotationf &rotation);
    void setInverse(const hkTransformf &);
    void _setInverse(const hkTransformf &t);
    void setMul(const hkQsTransformf &, const hkTransformf &);
    void setMul(const hkTransformf &, const hkTransformf &);
    void setMulInverseMul(const hkTransformf &, const hkTransformf &);
    void _setMulInverseMul(const hkTransformf &bTa, const hkTransformf &bTc);
    void setMulEq(const hkTransformf &);
    void get4x4ColumnMajor(double *) const;
    void get4x4ColumnMajor(float *) const;
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void setRows4(const hkVector4f &r0, const hkVector4f &r1, const hkVector4f &r2, const hkVector4f &r3);
    void setMulMulInverse(const hkTransformf &, const hkTransformf &);
    bool isOk() const;
    template <int I> const hkVector4f &getColumn() const;
    template <int I> void setColumn(const hkVector4f &c);
    template <int ROW, int COL> void setElement(const hkSimdFloat32 &s);
    const hkVector4f &getColumn(int x) const;
    hkVector4f &getColumn(int x);
protected:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

#include "havok/common/base/math/matrix/hktransformf.inl"
