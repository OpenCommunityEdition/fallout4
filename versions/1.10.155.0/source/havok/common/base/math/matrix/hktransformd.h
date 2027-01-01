#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQsTransformd;
class hkQuaterniond;
class hkSimdDouble64;
class hkTransformd;

class hkTransformd {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTransformd);
    HK_DECLARE_POD_TYPE();
    const double &operator()(int, int) const;
    double &operator()(int, int);
    void set(const hkRotationd &r, const hkVector4d &t);
    void set(const hkQuaterniond &r, const hkVector4d &t);
    void setIdentity();
    static const hkTransformd &getIdentity();
    bool isApproximatelyEqual(const hkTransformd &, double) const;
    unsigned int isApproximatelyEqualSimd(const hkTransformd &, const hkSimdDouble64 &) const;
    const hkVector4d &getTranslation() const;
    hkVector4d &getTranslation();
    void setTranslation(const hkVector4d &t);
    const hkRotationd &getRotation() const;
    hkRotationd &getRotation();
    void setRotation(const hkQuaterniond &rotation);
    void setRotation(const hkRotationd &rotation);
    void setInverse(const hkTransformd &);
    void _setInverse(const hkTransformd &t);
    void setMul(const hkQsTransformd &, const hkTransformd &);
    void setMul(const hkTransformd &, const hkTransformd &);
    void setMulInverseMul(const hkTransformd &, const hkTransformd &);
    void _setMulInverseMul(const hkTransformd &bTa, const hkTransformd &bTc);
    void setMulEq(const hkTransformd &);
    void get4x4ColumnMajor(float *) const;
    void get4x4ColumnMajor(double *) const;
    void set4x4ColumnMajor(const float *);
    void set4x4ColumnMajor(const double *);
    void setRows4(const hkVector4d &r0, const hkVector4d &r1, const hkVector4d &r2, const hkVector4d &r3);
    void setMulMulInverse(const hkTransformd &, const hkTransformd &);
    bool isOk() const;
    template <int I> const hkVector4d &getColumn() const;
    template <int I> void setColumn(const hkVector4d &c);
    template <int ROW, int COL> void setElement(const hkSimdDouble64 &s);
    const hkVector4d &getColumn(int x) const;
    hkVector4d &getColumn(int x);
protected:
    hkRotationd m_rotation;
    hkVector4d m_translation;
};

#include "havok/common/base/math/matrix/hktransformd.inl"
