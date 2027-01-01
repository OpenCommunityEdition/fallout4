#pragma once

class hkVector4fComparison;
template <int T> class hkSimdInt;

template <int T>
class hkSimdInt {
    // TODO typedef hkSimdInt<DEPENDENT> HalfInt
    // TODO typedef const hkSimdInt<DEPENDENT> & HalfIntParameter
public:
    void setFromInt32(int);
    void setAnd(const hkSimdInt<T> &, const hkSimdInt<T> &);
    void setOr(const hkSimdInt<T> &, const hkSimdInt<T> &);
    void setNot(const hkSimdInt<T> &);
    void setAbs(const hkSimdInt<T> &);
    void setNeg(const hkSimdInt<T> &);
    void increment();
    void setSelect(const hkVector4fComparison &, const hkSimdInt<T> &, const hkSimdInt<T> &);
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison equal(const hkSimdInt<T> &);
    const hkVector4fComparison greaterZero() const;
    void setZero();
    void setShiftLeft(const hkSimdInt<T> &, int);
    void setShiftRight(const hkSimdInt<T> &, int);
    void setFlipSign(const hkSimdInt<T> &, const hkVector4fComparison &);
    void setAdd(const hkSimdInt<T> &, const hkSimdInt<T> &);
    // TODO setUnsignedAdd: void setUnsignedAdd(const hkSimdInt<DEPENDENT> &, const hkSimdInt<DEPENDENT> &)
    void setSub(const hkSimdInt<T> &, const hkSimdInt<T> &);
    // TODO addMul: void addMul(const hkSimdInt<DEPENDENT> &, const hkSimdInt<DEPENDENT> &)
    // TODO subMul: void subMul(const hkSimdInt<DEPENDENT> &, const hkSimdInt<DEPENDENT> &)
    // TODO setMul: void setMul(const hkSimdInt<DEPENDENT> &, __int64)
    // TODO setMul: void setMul(const hkSimdInt<DEPENDENT> &, const hkSimdInt<DEPENDENT> &)
    void setUnsignedMul(const hkSimdInt<T> &, const hkSimdInt<T> &);
    void setUnsignedMul(const hkSimdInt<T> &, int);
    // TODO setUnsignedMul: void setUnsignedMul(const hkSimdInt<DEPENDENT> &, __int64)
    // TODO setUnsignedMul: void setUnsignedMul(const hkSimdInt<DEPENDENT> &, const hkSimdInt<DEPENDENT> &)
    int countLeadingZeros() const;
    static void computeUnsignedDivMod(const hkSimdInt<T> &, const hkSimdInt<T> &, hkSimdInt<T> &, hkSimdInt<T> &);
    static int computeDiv32(const hkSimdInt<T> &, const hkSimdInt<T> &);
    static int compareFractions(const hkSimdInt<T> &, const hkSimdInt<T> &, const hkSimdInt<T> &, const hkSimdInt<T> &);
    // TODO m_hi: its type differs between instantiations, such as ?
    // TODO m_lo: its type differs between instantiations, such as ?
};
