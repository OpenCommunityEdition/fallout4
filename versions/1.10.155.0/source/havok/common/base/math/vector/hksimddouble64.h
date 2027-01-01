#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/types/sse/hkssemathtypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"

class hkVector4dComparison;


// Every vector of hkVectorConstant.
extern const hkQuadDouble64 g_vectordConstants[];

namespace hkCompileError {

template <int N>
struct HK_SIMDDOUBLE_TEMPLATE_CONFIGURATION_NOT_IMPLEMENTED {
};

template <int N>
struct HK_SIMDDOUBLE_ILLEGAL_DIMENSION_USED {
};

template <int N>
struct HK_SIMDDOUBLE_ILLEGAL_CONSTANT_REQUEST {
};

}  // namespace hkCompileError

class hkSimdDouble64 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimdDouble64);
    HK_DECLARE_POD_TYPE();
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkSimdDouble64() {}
#endif
    static const hkSimdDouble64 convert(const __m128d &x);
    static hkSimdDouble64 fromFloat(const double &x);
    static hkSimdDouble64 fromHalf(const hkHalf &a);
    static hkSimdDouble64 fromUint16(const unsigned short &a);
    static hkSimdDouble64 fromUint8(const unsigned char &a);
    static hkSimdDouble64 fromInt32(const int &x);
    void operator=(const hkSimdDouble64 &v);
    void setFromFloat(const double &x);
    void setFromFloat(const float &x);
    void setFromHalf(const hkHalf &h);
    void setFromUint16(const unsigned short &a);
    void setFromUint8(const unsigned char &x);
    void setFromInt32(const int &a);
    void setZero();
    double getReal() const;
    void storeSaturateInt32(int *result) const;
    void storeSaturateUint16(unsigned short *a) const;
    static const hkSimdDouble64 getConstant(hkVectorConstant vectorConstant);
    template <int vectorConstant> static const hkSimdDouble64 getConstant();
    void setMax(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setMin(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setClamped(const hkSimdDouble64 &a, const hkSimdDouble64 &minVal, const hkSimdDouble64 &maxVal);
    void setClampedZeroOne(const hkSimdDouble64 &a);
    void setAbs(const hkSimdDouble64 &a);
    void setFloor(const hkSimdDouble64 &a);
    void setMod(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setFlipSign(const hkSimdDouble64 &a, const hkVector4dComparison &b);
    void setFlipSign(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setSelect(const hkVector4dComparison &comp, const hkSimdDouble64 &trueValue, const hkSimdDouble64 &falseValue);
    void zeroIfFalse(const hkVector4dComparison &comp);
    void zeroIfTrue(const hkVector4dComparison &comp);
    const hkSimdDouble64 operator-(const hkSimdDouble64 &r) const;
    const hkSimdDouble64 operator-() const;
    const hkSimdDouble64 operator+(const hkSimdDouble64 &r) const;
    const hkSimdDouble64 operator*(const hkSimdDouble64 & r) const;
    const hkSimdDouble64 operator/(const hkSimdDouble64 &r) const;
    void add(const hkSimdDouble64 &a);
    void sub(const hkSimdDouble64 &a);
    void mul(const hkSimdDouble64 &a);
    void div(const hkSimdDouble64 &a);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void div(const hkSimdDouble64 &a);
    void setAdd(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setSub(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setDiv(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setDiv(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void addMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void subMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b);
    void setAddMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &c);
    void setSubMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &c);
    void setInterpolate(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &c);
    bool operator<(const hkSimdDouble64 &r) const;
    bool operator<=(const hkSimdDouble64 &r) const;
    bool operator>(const hkSimdDouble64 &a) const;
    bool operator>=(const hkSimdDouble64 &r) const;
    bool operator==(const hkSimdDouble64 &a) const;
    bool operator!=(const hkSimdDouble64 &a) const;
    unsigned int isSignBitSet() const;
    unsigned int isSignBitClear() const;
    unsigned int isLess(const hkSimdDouble64 &a) const;
    unsigned int isLessEqual(const hkSimdDouble64 &a) const;
    unsigned int isGreater(const hkSimdDouble64 &a) const;
    unsigned int isGreaterEqual(const hkSimdDouble64 &a) const;
    unsigned int isEqual(const hkSimdDouble64 &a) const;
    unsigned int isNotEqual(const hkSimdDouble64 &a) const;
    unsigned int isLessZero() const;
    unsigned int isLessEqualZero() const;
    unsigned int isGreaterZero() const;
    unsigned int isGreaterEqualZero() const;
    unsigned int isEqualZero() const;
    unsigned int isNotEqualZero() const;
    unsigned int isOk() const;
    const hkVector4dComparison signBitSet() const;
    const hkVector4dComparison signBitClear() const;
    const hkVector4dComparison less(const hkSimdDouble64 &a) const;
    const hkVector4dComparison lessEqual(const hkSimdDouble64 &a) const;
    const hkVector4dComparison greater(const hkSimdDouble64 &a) const;
    const hkVector4dComparison greaterEqual(const hkSimdDouble64 &a) const;
    const hkVector4dComparison equal(const hkSimdDouble64 &a) const;
    const hkVector4dComparison notEqual(const hkSimdDouble64 &a) const;
    const hkVector4dComparison lessZero() const;
    const hkVector4dComparison lessEqualZero() const;
    const hkVector4dComparison greaterZero() const;
    const hkVector4dComparison greaterEqualZero() const;
    const hkVector4dComparison equalZero() const;
    const hkVector4dComparison notEqualZero() const;
    bool approxEqual(const hkSimdDouble64 &v, const hkSimdDouble64 &epsilon) const;
    const hkSimdDouble64 sqrt() const;
    template <hkMathAccuracyMode A, hkMathNegSqrtMode D> const hkSimdDouble64 sqrt() const;
    const hkSimdDouble64 sqrtInverse() const;
    template <hkMathAccuracyMode A, hkMathNegSqrtMode D> const hkSimdDouble64 sqrtInverse() const;
    void setReciprocal(const hkSimdDouble64 &a);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setReciprocal(const hkSimdDouble64 &a);
    const hkSimdDouble64 reciprocal() const;
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> const hkSimdDouble64 reciprocal() const;
    template <int N> void load(const double *p);
    template <int N, hkMathIoMode A> void load(const double *p);
    template <int N> void store(double *p) const;
    template <int N, hkMathIoMode A> void store(double *p) const;
    template <int N, hkMathIoMode A, hkMathRoundingMode R> void store(double *p) const;
    __m128d m_real;
};

#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hksimddouble64.inl"
#include "havok/common/base/math/vector/sse/hkssesimdreal_d.inl"
