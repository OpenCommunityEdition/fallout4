#pragma once
#include <emmintrin.h>
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"

class hkInt64Vector4;

// A signed integer of N bits, made of two halves.
template <int N>
class hkSimdInt {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimdInt<N>);
    void setFromInt32(int i);
    void setZero();
    void setNot(const hkSimdInt<N> &a);
    void setAnd(const hkSimdInt<N> &a, const hkSimdInt<N> &b);
    void setOr(const hkSimdInt<N> &a, const hkSimdInt<N> &b);
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison lessZero() const;
    void increment();
    void setNeg(const hkSimdInt<N> &a);
    void setAbs(const hkSimdInt<N> &a);
    void setSelect(const hkVector4fComparison &comp, const hkSimdInt<N> &trueValue, const hkSimdInt<N> &falseValue);
    const hkVector4fComparison equal(const hkSimdInt<N> &a);
    void setFlipSign(const hkSimdInt<N> &a, const hkVector4fComparison &mask);
    void setAdd(const hkSimdInt<N> &a, const hkSimdInt<N> &b);
    void setSub(const hkSimdInt<N> &a, const hkSimdInt<N> &b);
    void addMul(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b);
    void subMul(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b);
    int countLeadingZeros() const;
    void setShiftLeft(const hkSimdInt<N> &a, int shift);
    void setShiftRight(const hkSimdInt<N> &a, int shift);
    template <int S> void setShiftLeft(const hkSimdInt<N> &a);
    template <int S> void setShiftRight(const hkSimdInt<N> &a);
    void setUnsignedAdd(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b);
    void setUnsignedMul(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b);
    void setUnsignedMul(const hkSimdInt<N / 2> &a, __int64 b);
    void setUnsignedMul(const hkSimdInt<N> &a, const hkSimdInt<N> &b);
    void setUnsignedMul(const hkSimdInt<N> &a, int b);
    void setMul(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b);
    void setMul(const hkSimdInt<N / 2> &a, __int64 b);
    static void computeUnsignedDivMod(const hkSimdInt<N> &numerator, const hkSimdInt<N> &denominator, hkSimdInt<N> &quotient,
                                      hkSimdInt<N> &remainder);
    static int compareFractions(const hkSimdInt<N> &numA, const hkSimdInt<N> &denA, const hkSimdInt<N> &numB, const hkSimdInt<N> &denB);
    static int computeDiv32(const hkSimdInt<N> &numerator, const hkSimdInt<N> &denominator);

    hkSimdInt<N / 2> m_high;
    hkSimdInt<N / 2> m_low;
};

template <>
class hkSimdInt<128> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimdInt<128>);
    void setFromInt32(int i);
    void setFromInt64(__int64 i);
    void setFromUint64(unsigned __int64 i);
    void setZero();
    void setNeg(const hkSimdInt<128> &a);
    void setAbs(const hkSimdInt<128> &a);
    void setAdd(const hkSimdInt<128> &a, const hkSimdInt<128> &b);
    void setSub(const hkSimdInt<128> &a, const hkSimdInt<128> &b);
    void setFlipSign(const hkSimdInt<128> &a, const hkVector4fComparison &mask);
    void increment();
    void setSelect(const hkVector4fComparison &comp, const hkSimdInt<128> &trueValue, const hkSimdInt<128> &falseValue);
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison equal(const hkSimdInt<128> &a) const;
    template <class CMP> const CMP lessZero() const;
    template <class CMP> const CMP equalZero() const;
    void setAnd(const hkSimdInt<128> &a, const hkSimdInt<128> &b);
    void setNot(const hkSimdInt<128> &a);
    void setOr(const hkSimdInt<128> &a, const hkSimdInt<128> &b);
    void setXor(const hkSimdInt<128> &a, const hkSimdInt<128> &b);
    void setShiftLeft(const hkSimdInt<128> &a, int shift);
    void setShiftRight(const hkSimdInt<128> &a, int shift);
    template <int S> void setShiftLeft(const hkSimdInt<128> &a);
    template <int S> void setShiftRight(const hkSimdInt<128> &a);
    // With UNSIGNED, zeros come in, otherwise the sign.
    template <int S, int UNSIGNED> void setShiftRight(const hkSimdInt<128> &a);
    void setMul(const hkSimdInt<128> &a, __int64 b);
    void setUnsignedMul(__int64, __int64);
    template <int I> int getWord() const;
    template <int I> __int64 getDoubleWord() const;
    int countLeadingZeros() const;
    int countTrailingZeros() const;
    void setGreatestCommonDivisor(const hkSimdInt<128> &a, const hkSimdInt<128> &b);
    void setUnsignedDiv(const hkSimdInt<128> &a, const hkSimdInt<128> &b);

    __m128i m_quad;
};

// The three classes use each other, so that the bodies come after all of them, here.
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/largeint/hkint128vector4.h"
#include "havok/common/base/math/largeint/sse/hkssesimdint128.inl"
#include "havok/common/base/math/largeint/sse/hksseint128vector4.inl"
#include "havok/common/base/math/largeint/sse/hksseint64vector4.inl"
#include "havok/common/base/math/largeint/hksimdint128.inl"
#include "havok/common/base/math/largeint/sse/hkssesimdint.inl"
#include "havok/common/base/math/largeint/hksimdint.inl"
#include "havok/common/base/math/largeint/hkint128vector4.inl"
#include "havok/common/base/math/largeint/hkint64vector4.inl"
