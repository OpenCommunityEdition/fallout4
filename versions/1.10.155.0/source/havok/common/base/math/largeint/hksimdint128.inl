#pragma once

inline void hkSimdInt<128>::setNeg(const hkSimdInt<128> &a) {
    setNot(a);
    increment();
}

inline void hkSimdInt<128>::setFlipSign(const hkSimdInt<128> &a, const hkVector4fComparison &mask) {
    hkSimdInt<128> neg;
    neg.setNeg(a);
    setSelect(mask, neg, a);
}

inline void hkSimdInt<128>::setAbs(const hkSimdInt<128> &a) {
    hkSimdInt<128> neg;
    neg.setNeg(a);
    setSelect(a.lessZero(), neg, a);
}

// Shifts of any number of bits go in steps of 64, 32, 16 and so on. The last one is there twice, for a shift of 128.
namespace hkSimdInt128Impl {

template <int S, int STEP>
static inline void shlHelper(hkSimdInt<128> &value, hkIntVector &left, hkIntVector &step) {
    const hkVector4fComparison enough = left.greaterEqualS32(step);
    hkSimdInt<128> shifted;
    shifted.setShiftLeft<S>(value);
    value.setSelect(enough, shifted, value);
    hkIntVector rest;
    rest.setSubU32(left, step);
    left.setSelect(enough, rest, left);
    step.setShiftRightS32<STEP>(step);
}

template <int S, int STEP>
static inline void shrHelper(hkSimdInt<128> &value, hkIntVector &left, hkIntVector &step) {
    const hkVector4fComparison enough = left.greaterEqualS32(step);
    hkSimdInt<128> shifted;
    shifted.setShiftRight<S>(value);
    value.setSelect(enough, shifted, value);
    hkIntVector rest;
    rest.setSubU32(left, step);
    left.setSelect(enough, rest, left);
    step.setShiftRightS32<STEP>(step);
}

}  // namespace hkSimdInt128Impl

inline void hkSimdInt<128>::setShiftLeft(const hkSimdInt<128> &a, int shift) {
    hkIntVector left;
    left.setAll(shift);
    hkIntVector step;
    step.setAll(64);
    hkSimdInt<128> value = a;
    hkSimdInt128Impl::shlHelper<64, 1>(value, left, step);
    hkSimdInt128Impl::shlHelper<32, 1>(value, left, step);
    hkSimdInt128Impl::shlHelper<16, 1>(value, left, step);
    hkSimdInt128Impl::shlHelper<8, 1>(value, left, step);
    hkSimdInt128Impl::shlHelper<4, 1>(value, left, step);
    hkSimdInt128Impl::shlHelper<2, 1>(value, left, step);
    hkSimdInt128Impl::shlHelper<1, 0>(value, left, step);
    hkSimdInt128Impl::shlHelper<1, 0>(value, left, step);
    *this = value;
}

inline void hkSimdInt<128>::setShiftRight(const hkSimdInt<128> &a, int shift) {
    hkIntVector left;
    left.setAll(shift);
    hkIntVector step;
    step.setAll(64);
    hkSimdInt<128> value = a;
    hkSimdInt128Impl::shrHelper<64, 1>(value, left, step);
    hkSimdInt128Impl::shrHelper<32, 1>(value, left, step);
    hkSimdInt128Impl::shrHelper<16, 1>(value, left, step);
    hkSimdInt128Impl::shrHelper<8, 1>(value, left, step);
    hkSimdInt128Impl::shrHelper<4, 1>(value, left, step);
    hkSimdInt128Impl::shrHelper<2, 1>(value, left, step);
    hkSimdInt128Impl::shrHelper<1, 0>(value, left, step);
    hkSimdInt128Impl::shrHelper<1, 0>(value, left, step);
    *this = value;
}

inline void hkSimdInt<128>::setSub(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    hkSimdInt<128> neg;
    neg.setNeg(b);
    setAdd(a, neg);
}

// The binary algorithm.
inline void hkSimdInt<128>::setGreatestCommonDivisor(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    if (a.equalZero().anyIsSet()) {
        *this = b;
        return;
    }
    if (b.equalZero().anyIsSet()) {
        *this = a;
        return;
    }

    const int shiftA = a.countTrailingZeros();
    const int shiftB = b.countTrailingZeros();
    const int shift = hkMath::min2(shiftA, shiftB);
    hkSimdInt<128> u;
    hkSimdInt<128> v;
    u.setShiftRight(a, shiftA);
    v.setShiftRight(b, shift);
    do {
        v.setShiftRight(v, v.countTrailingZeros());

        // The smaller one and the difference
        hkSimdInt<128> diff;
        diff.setSub(v, u);
        const hkVector4fComparison less = diff.lessZero();
        hkSimdInt<128> neg;
        neg.setNeg(diff);
        u.setSelect(less, v, u);
        v.setSelect(less, neg, diff);
    } while (!v.equalZero().anyIsSet());
    setShiftLeft(u, shift);
}

inline void hkSimdInt<128>::setMul(const hkSimdInt<128> &a, __int64 b) {
    hkSimdInt<128> absA;
    absA.setAbs(a);
    hkSimdInt<128> absB;
    absB.setFromUint64(hkMath::abs(b));

    // The low and the high half of a, each times b
    hkInt64Vector4 va;
    hkInt64Vector4 vb;
    va.loadXy(absA);
    vb.loadXy(absB);
    vb.loadZw(absB);
    va.setPermutation<0x0110>(va);
    hkInt64Vector4 product;
    product.setUnsignedMul_128<2>(va, vb);
    hkSimdInt<128> low;
    hkSimdInt<128> high;
    product.storeXy(low);
    product.storeZw(high);

    high.setShiftLeft<64>(high);
    high.setShiftRight<64>(high);
    hkSimdInt<128> middle;
    middle.setShiftRight<64>(low);
    middle.setAdd(high, middle);
    low.setShiftLeft<64>(low);
    low.setShiftRight<64>(low);
    middle.setShiftLeft<64>(middle);
    hkSimdInt<128> result;
    result.setOr(middle, low);

    // Negative if one is negative and the other one positive
    const hkVector4fComparison negA = a.lessZero();
    hkVector4fComparison negB;
    hkVector4fComparison zeroB;
    negB.set(static_cast<hkVector4ComparisonMask::Mask>((b >> 63) & hkVector4ComparisonMask::MASK_XYZW));
    zeroB.set(b == 0 ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
    hkVector4fComparison notPositiveA;
    hkVector4fComparison notPositiveB;
    notPositiveA.setOr(a.equalZero(), negA);
    notPositiveB.setOr(zeroB, negB);
    hkVector4fComparison onlyA;
    hkVector4fComparison onlyB;
    onlyA.setAndNot(negA, notPositiveB);
    onlyB.setAndNot(negB, notPositiveA);
    onlyA.setOr(onlyB, onlyA);
    setFlipSign(result, onlyA);
}
