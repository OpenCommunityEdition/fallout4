#pragma once
#include <emmintrin.h>

class hkVector4fComparison;
template <int N> class hkSimdInt;

template <int N>
class hkSimdInt {
public:
    void setFromInt32(int);
    void setFromInt64(__int64);
    void setFromUint64(unsigned __int64);
    void setZero();
    void setNeg(const hkSimdInt<N> &);
    void setAbs(const hkSimdInt<N> &);
    void setAdd(const hkSimdInt<N> &, const hkSimdInt<N> &);
    void setSub(const hkSimdInt<N> &, const hkSimdInt<N> &);
    void setFlipSign(const hkSimdInt<N> &, const hkVector4fComparison &);
    void increment();
    void setSelect(const hkVector4fComparison &, const hkSimdInt<N> &, const hkSimdInt<N> &);
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison equal(const hkSimdInt<N> &) const;
    void setAnd(const hkSimdInt<N> &, const hkSimdInt<N> &);
    void setNot(const hkSimdInt<N> &);
    void setOr(const hkSimdInt<N> &, const hkSimdInt<N> &);
    void setXor(const hkSimdInt<N> &, const hkSimdInt<N> &);
    void setShiftLeft(const hkSimdInt<N> &, int);
    void setShiftRight(const hkSimdInt<N> &, int);
    void setMul(const hkSimdInt<N> &, __int64);
    void setUnsignedMul(__int64, __int64);
    int countLeadingZeros() const;
    int countTrailingZeros() const;
    void setGreatestCommonDivisor(const hkSimdInt<N> &, const hkSimdInt<N> &);
    void setUnsignedDiv(const hkSimdInt<N> &, const hkSimdInt<N> &);
    static int computeDiv32(const hkSimdInt<N> &, const hkSimdInt<N> &);
    __m128i m_quad;
};
