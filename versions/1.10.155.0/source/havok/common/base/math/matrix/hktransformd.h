#pragma once
#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkQsTransformd;
class hkQuaterniond;
class hkSimdDouble64;
class hkTransformd;
namespace hkTrait { template <int T> struct TraitBool; }

class hkTransformd {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    const double & operator()(int, int) const;
    double & operator()(int, int);
    void set(const hkRotationd &, const hkVector4d &);
    void set(const hkQuaterniond &, const hkVector4d &);
    void setIdentity();
    static const hkTransformd & getIdentity();
    bool isApproximatelyEqual(const hkTransformd &, double) const;
    unsigned int isApproximatelyEqualSimd(const hkTransformd &, const hkSimdDouble64 &) const;
    const hkVector4d & getTranslation() const;
    hkVector4d & getTranslation();
    void setTranslation(const hkVector4d &);
    const hkRotationd & getRotation() const;
    hkRotationd & getRotation();
    void setRotation(const hkQuaterniond &);
    void setRotation(const hkRotationd &);
    void setInverse(const hkTransformd &);
    void _setInverse(const hkTransformd &);
    void setMul(const hkQsTransformd &, const hkTransformd &);
    void setMul(const hkTransformd &, const hkTransformd &);
    void setMulInverseMul(const hkTransformd &, const hkTransformd &);
    void _setMulInverseMul(const hkTransformd &, const hkTransformd &);
    void setMulEq(const hkTransformd &);
    void get4x4ColumnMajor(double *) const;
    void get4x4ColumnMajor(float *) const;
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void setRows4(const hkVector4d &, const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void setMulMulInverse(const hkTransformd &, const hkTransformd &);
    bool isOk() const;
    const hkVector4d & getColumn(int) const;
    hkVector4d & getColumn(int);
protected:
    hkRotationd m_rotation;  // 0x0
    hkVector4d m_translation;  // 0x60
};
