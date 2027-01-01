#pragma once

inline void hkInt128Vector4::set(const hkSimdInt<128> &x, const hkSimdInt<128> &y, const hkSimdInt<128> &z, const hkSimdInt<128> &w) {
    m_x = x;
    m_y = y;
    m_z = z;
    m_w = w;
}

inline void hkInt128Vector4::setAll(int i) {
    m_x.setFromInt32(i);
    m_y = m_x;
    m_z = m_x;
    m_w = m_x;
}

template <>
inline void hkInt128Vector4::setAbs<3>(const hkInt128Vector4 &a) {
    m_x.setAbs(a.m_x);
    m_y.setAbs(a.m_y);
    m_z.setAbs(a.m_z);
}

template <>
inline void hkInt128Vector4::setMul<3>(const hkInt64Vector4 &a, const hkInt64Vector4 &b) {
    // A product is negative if one is negative and the other one positive.
    const hkVector4fComparison negA = a.lessZero();
    const hkVector4fComparison negB = b.lessZero();
    hkVector4fComparison notPositiveA;
    hkVector4fComparison notPositiveB;
    notPositiveA.setOr(a.equalZero(), negA);
    notPositiveB.setOr(b.equalZero(), negB);
    hkVector4fComparison flip;
    hkVector4fComparison flipB;
    flip.setAndNot(negA, notPositiveB);
    flipB.setAndNot(negB, notPositiveA);
    flip.setOr(flip, flipB);

    hkInt64Vector4 absA;
    hkInt64Vector4 absB;
    absA.setFlipSign(a, negA);
    absB.setFlipSign(b, negB);
    hkInt64Vector4 yw;
    yw.setUnsignedMul_128<2>(absA, absB);
    absA.setPermutation<0x1032>(absA);
    absB.setPermutation<0x1032>(absB);
    hkInt64Vector4 xz;
    xz.setUnsignedMul_128<2>(absA, absB);

    xz.storeXy(m_x);
    xz.storeZw(m_z);
    yw.storeXy(m_y);
    setFlipSign<3>(*this, flip);
}

template <>
inline void hkInt128Vector4::setMul<3>(const hkSimdInt<128> &a, const hkInt64Vector4 &b) {
    m_x.setMul(a, b.getComponent<0>());
    m_y.setMul(a, b.getComponent<1>());
    m_z.setMul(a, b.getComponent<2>());
}

template <>
inline void hkInt128Vector4::setSub<3>(const hkInt128Vector4 &a, const hkInt128Vector4 &b) {
    m_x.setSub(a.m_x, b.m_x);
    m_y.setSub(a.m_y, b.m_y);
    m_z.setSub(a.m_z, b.m_z);
}

template <int N>
inline void hkInt128Vector4::subMul(const hkSimdInt<128> &a, const hkInt64Vector4 &b) {
    hkInt128Vector4 product;
    product.setMul<N>(a, b);
    setSub<N>(*this, product);
}

template <>
inline const hkSimdInt<256> hkInt128Vector4::dot<3>(const hkInt64Vector4 &a) {
    hkSimdInt<256> x;
    hkSimdInt<256> y;
    hkSimdInt<256> z;
    x.setMul(m_x, a.getComponent<0>());
    y.setMul(m_y, a.getComponent<1>());
    z.setMul(m_z, a.getComponent<2>());
    x.setAdd(x, y);
    x.setAdd(x, z);
    return x;
}

template <>
inline const hkSimdInt<256> hkInt128Vector4::dot<3>(const hkInt128Vector4 &a) {
    hkSimdInt<256> sum;
    sum.setMul(m_x, a.m_x);
    sum.addMul(m_y, a.m_y);
    sum.addMul(m_z, a.m_z);
    return sum;
}

inline void hkInt128Vector4::setCross(const hkInt64Vector4 &a, const hkInt64Vector4 &b) {
    hkInt64Vector4 a_yzxw;
    hkInt64Vector4 a_zxyw;
    hkInt64Vector4 b_yzxw;
    hkInt64Vector4 b_zxyw;
    a_yzxw.setPermutation<0x1203>(a);
    a_zxyw.setPermutation<0x2013>(a);
    b_yzxw.setPermutation<0x1203>(b);
    b_zxyw.setPermutation<0x2013>(b);
    hkInt128Vector4 p;
    hkInt128Vector4 n;
    p.setMul<3>(a_yzxw, b_zxyw);
    n.setMul<3>(a_zxyw, b_yzxw);
    setSub<3>(p, n);
}

inline const hkSimdInt<128> hkInt128Vector4::getComponent(int i) const {
    return (&m_x)[i];
}

template <>
inline void hkInt128Vector4::setUnsignedDiv<3>(const hkInt128Vector4 &a, const hkInt128Vector4 &b) {
    m_x.setUnsignedDiv(a.m_x, b.m_x);
    m_y.setUnsignedDiv(a.m_y, b.m_y);
    m_z.setUnsignedDiv(a.m_z, b.m_z);
}

template <>
inline const hkVector4fComparison hkInt128Vector4::less<3>(const hkInt128Vector4 &a) const {
    hkInt128Vector4 diff;
    diff.setSub<3>(*this, a);
    return diff.lessZero();
}

template <>
inline int hkInt128Vector4::getIndexOfMaxComponent<3>() const {
    // y < x, z < x and z < y pick one of eight cases.
    hkInt128Vector4 b;
    hkInt128Vector4 a;
    b.set(m_x, m_x, m_y, m_y);
    a.set(m_y, m_z, m_z, m_z);
    const int mask = a.less<3>(b).getMask<hkVector4ComparisonMask::MASK_XYZ>();
    return (0x192a >> (mask * 2)) & 3;
}
