#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/header/hkmathheaderconstantdefinitions.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"

class hkVector4fComparison;

// Every vector of hkVectorConstant.
extern const __m128 g_vectorfConstants[];

namespace hkCompileError {

template <int N>
struct HK_SIMDFLOAT_TEMPLATE_CONFIGURATION_NOT_IMPLEMENTED {
};

template <int N>
struct HK_SIMDFLOAT_ILLEGAL_DIMENSION_USED {
};

template <int N>
struct HK_SIMDFLOAT_ILLEGAL_CONSTANT_REQUEST {
};

}  // namespace hkCompileError

class hkSimdFloat32 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimdFloat32);
    HK_DECLARE_POD_TYPE();
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkSimdFloat32() {}
    explicit hkSimdFloat32(const float &x);
    explicit hkSimdFloat32(const __m128 &x) : m_real(x) {}
#endif
    static const hkSimdFloat32 convert(const __m128 &x);
    static hkSimdFloat32 fromFloat(const float &x);
    static hkSimdFloat32 fromHalf(const hkHalf &a);
    static hkSimdFloat32 fromUint16(const unsigned short &a);
    static hkSimdFloat32 fromUint8(const unsigned char &a);
    static hkSimdFloat32 fromInt32(const int &x);
    void operator=(const hkSimdFloat32 &v);
    void setFromFloat(const double &x);
    void setFromFloat(const float &x);
    void setFromHalf(const hkHalf &h);
    void setFromUint16(const unsigned short &a);
    void setFromUint8(const unsigned char &x);
    void setFromInt32(const int &a);
    void setZero();
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
    operator float() const;
#endif
    float getReal() const;
    void storeSaturateInt32(int *result) const;
    void storeSaturateUint16(unsigned short *a) const;
    static const hkSimdFloat32 getConstant(hkVectorConstant vectorConstant);
    template <int vectorConstant> static const hkSimdFloat32 getConstant();
    void setMax(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setMin(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setClamped(const hkSimdFloat32 &a, const hkSimdFloat32 &minVal, const hkSimdFloat32 &maxVal);
    void setClampedZeroOne(const hkSimdFloat32 &a);
    void setAbs(const hkSimdFloat32 &a);
    void setFloor(const hkSimdFloat32 &a);
    void setMod(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setFlipSign(const hkSimdFloat32 &a, const hkVector4fComparison &b);
    void setFlipSign(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setSelect(const hkVector4fComparison &comp, const hkSimdFloat32 &trueValue, const hkSimdFloat32 &falseValue);
    void zeroIfFalse(const hkVector4fComparison &comp);
    void zeroIfTrue(const hkVector4fComparison &comp);
    const hkSimdFloat32 operator-(const hkSimdFloat32 &r) const;
    const hkSimdFloat32 operator-() const;
    const hkSimdFloat32 operator+(const hkSimdFloat32 &r) const;
    const hkSimdFloat32 operator*(const hkSimdFloat32 & r) const;
    const hkSimdFloat32 operator/(const hkSimdFloat32 &r) const;
    void add(const hkSimdFloat32 &a);
    void sub(const hkSimdFloat32 &a);
    void mul(const hkSimdFloat32 &a);
    void div(const hkSimdFloat32 &a);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void div(const hkSimdFloat32 &a);
    void setAdd(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setSub(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setDiv(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setDiv(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void addMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void subMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b);
    void setAddMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &c);
    void setSubMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &c);
    void setInterpolate(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &c);
    // The objects that allow the conversion to float compare with functions outside of the class instead.
#ifdef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
    bool operator<(const hkSimdFloat32 &r) const;
    bool operator<=(const hkSimdFloat32 &r) const;
    bool operator>(const hkSimdFloat32 &a) const;
    bool operator>=(const hkSimdFloat32 &r) const;
    bool operator==(const hkSimdFloat32 &a) const;
    bool operator!=(const hkSimdFloat32 &a) const;
#endif
    unsigned int isSignBitSet() const;
    unsigned int isSignBitClear() const;
    unsigned int isLess(const hkSimdFloat32 &a) const;
    unsigned int isLessEqual(const hkSimdFloat32 &a) const;
    unsigned int isGreater(const hkSimdFloat32 &a) const;
    unsigned int isGreaterEqual(const hkSimdFloat32 &a) const;
    unsigned int isEqual(const hkSimdFloat32 &a) const;
    unsigned int isNotEqual(const hkSimdFloat32 &a) const;
    unsigned int isLessZero() const;
    unsigned int isLessEqualZero() const;
    unsigned int isGreaterZero() const;
    unsigned int isGreaterEqualZero() const;
    unsigned int isEqualZero() const;
    unsigned int isNotEqualZero() const;
    unsigned int isOk() const;
    const hkVector4fComparison signBitSet() const;
    const hkVector4fComparison signBitClear() const;
    const hkVector4fComparison less(const hkSimdFloat32 &a) const;
    const hkVector4fComparison lessEqual(const hkSimdFloat32 &a) const;
    const hkVector4fComparison greater(const hkSimdFloat32 &a) const;
    const hkVector4fComparison greaterEqual(const hkSimdFloat32 &a) const;
    const hkVector4fComparison equal(const hkSimdFloat32 &a) const;
    const hkVector4fComparison notEqual(const hkSimdFloat32 &a) const;
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison lessEqualZero() const;
    const hkVector4fComparison greaterZero() const;
    const hkVector4fComparison greaterEqualZero() const;
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison notEqualZero() const;
    hkVector4fComparison compareGreaterThan(const hkSimdFloat32 &a) const;
    hkVector4fComparison isNegative() const;
    bool approxEqual(const hkSimdFloat32 &v, const hkSimdFloat32 &epsilon) const;
    const hkSimdFloat32 sqrt() const;
    template <hkMathAccuracyMode A, hkMathNegSqrtMode D> const hkSimdFloat32 sqrt() const;
    const hkSimdFloat32 sqrtInverse() const;
    template <hkMathAccuracyMode A, hkMathNegSqrtMode D> const hkSimdFloat32 sqrtInverse() const;
    void setReciprocal(const hkSimdFloat32 &a);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setReciprocal(const hkSimdFloat32 &a);
    const hkSimdFloat32 reciprocal() const;
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> const hkSimdFloat32 reciprocal() const;
    template <int N> void load(const float *p);
    template <int N> void load(const hkHalf *p);
    template <int N, hkMathIoMode A> void load(const float *p);
    template <int N> void store(float *p) const;
    template <int N> void store(hkHalf *p) const;
    template <int N, hkMathIoMode A> void store(float *p) const;
    __m128 m_real;
};

#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/hksimdfloat32.inl"
#include "havok/common/base/math/vector/sse/hkssesimdreal.inl"

namespace hkMath {

__forceinline int isNegative(const hkSimdFloat32 &r) {
    return r.getReal() < 0.0f;
}

}  // namespace hkMath

#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

__forceinline unsigned int operator<(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    return a.isLess(b);
}

__forceinline unsigned int operator<(const hkSimdFloat32 &a, float b) {
    return a.getReal() < b;
}

__forceinline unsigned int operator<(float a, const hkSimdFloat32 &b) {
    return a < b.getReal();
}

__forceinline bool operator<=(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    return a.isLessEqual(b) ? true : false;
}

__forceinline bool operator<=(const hkSimdFloat32 &a, float b) {
    return a.getReal() <= b;
}

__forceinline bool operator<=(float a, const hkSimdFloat32 &b) {
    return a <= b.getReal();
}

__forceinline unsigned int operator>(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    return a.isGreater(b);
}

__forceinline unsigned int operator>(const hkSimdFloat32 &a, float b) {
    return a.getReal() > b;
}

__forceinline unsigned int operator>(float a, const hkSimdFloat32 &b) {
    return a > b.getReal();
}

__forceinline bool operator>=(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    return a.isGreaterEqual(b) ? true : false;
}

__forceinline bool operator>=(const hkSimdFloat32 &a, float b) {
    return a.getReal() >= b;
}

__forceinline bool operator>=(float a, const hkSimdFloat32 &b) {
    return a >= b.getReal();
}

#endif
