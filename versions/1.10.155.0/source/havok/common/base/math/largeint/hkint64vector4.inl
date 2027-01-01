#pragma once

inline void hkInt64Vector4::setAbs(const hkInt64Vector4 &a) {
    setFlipSign(a, a.lessZero());
}

inline void hkInt64Vector4::setFlipSign(const hkInt64Vector4 &a, const hkVector4fComparison &mask) {
    hkInt64Vector4 neg;
    neg.setNeg<4>(a);
    setSelect(mask, neg, a);
}

template <int N>
inline int hkInt64Vector4::getIndexOfMaxComponent() const {
    hkInt64Vector4 maximum;
    maximum.setAll(horizontalMax<N>());
    hkVector4fComparison cmp = equal(maximum);
    hkVector4fComparison used;
    used.set<hkVector4ComparisonMask::Mask((1 << N) - 1)>();
    cmp.setAnd(cmp, used);
    return cmp.getIndexOfFirstComponentSet();
}

template <>
inline void hkInt64Vector4::countLeadingZeros<1>(hkIntVector &out) const {
    out.setComponent<0>(hkMath::countLeadingZeros<unsigned __int64>(getComponent<0>()));
}

template <int N>
inline void hkInt64Vector4::countLeadingZeros(hkIntVector &out) const {
    countLeadingZeros<N - 1>(out);
    out.setComponent<N - 1>(hkMath::countLeadingZeros<unsigned __int64>(getComponent<N - 1>()));
}
