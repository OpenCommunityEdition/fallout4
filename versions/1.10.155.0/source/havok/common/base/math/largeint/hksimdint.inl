#pragma once

template <int N>
inline void hkSimdInt<N>::setFromInt32(int i) {
    m_low.setFromInt32(i);
    m_high = m_low;
    m_high.template setShiftRight<N / 2>(m_high);
}

template <>
inline void hkSimdInt<512>::setFromInt32(int i) {
    m_low.setFromInt32(i);
    m_high.m_low = m_high.m_high = m_low.m_high;
}

template <int N>
inline void hkSimdInt<N>::setZero() {
    m_low.setZero();
    m_high.setZero();
}

template <int N>
inline void hkSimdInt<N>::setNot(const hkSimdInt<N> &a) {
    m_high.setNot(a.m_high);
    m_low.setNot(a.m_low);
}

template <int N>
inline void hkSimdInt<N>::setAnd(const hkSimdInt<N> &a, const hkSimdInt<N> &b) {
    m_low.setAnd(a.m_low, b.m_low);
    m_high.setAnd(a.m_high, b.m_high);
}

template <int N>
inline void hkSimdInt<N>::setOr(const hkSimdInt<N> &a, const hkSimdInt<N> &b) {
    m_low.setOr(a.m_low, b.m_low);
    m_high.setOr(a.m_high, b.m_high);
}

template <int N>
inline const hkVector4fComparison hkSimdInt<N>::equalZero() const {
    hkSimdInt<N / 2> bits;
    bits.setOr(m_low, m_high);
    return bits.equalZero();
}

template <int N>
inline const hkVector4fComparison hkSimdInt<N>::lessZero() const {
    return m_high.lessZero();
}

// The high half goes up if the low one was all ones.
template <int N>
inline void hkSimdInt<N>::increment() {
    hkSimdInt<N / 2> low = m_low;
    low.increment();
    hkSimdInt<N / 2> high = m_high;
    high.increment();
    hkSimdInt<N / 2> minusOne;
    minusOne.setFromInt32(-1);
    m_high.setSelect(m_low.equal(minusOne), high, m_high);
    m_low = low;
}

template <int N>
inline void hkSimdInt<N>::setNeg(const hkSimdInt<N> &a) {
    setNot(a);
    increment();
}

template <int N>
inline void hkSimdInt<N>::setAbs(const hkSimdInt<N> &a) {
    hkSimdInt<N> neg;
    neg.setNeg(a);
    setSelect(a.lessZero(), neg, a);
}

template <int N>
inline void hkSimdInt<N>::setSelect(const hkVector4fComparison &comp, const hkSimdInt<N> &trueValue, const hkSimdInt<N> &falseValue) {
    m_high.setSelect(comp, trueValue.m_high, falseValue.m_high);
    m_low.setSelect(comp, trueValue.m_low, falseValue.m_low);
}

template <int N>
inline const hkVector4fComparison hkSimdInt<N>::equal(const hkSimdInt<N> &a) {
    const hkVector4fComparison high = m_high.equal(a.m_high);
    const hkVector4fComparison low = m_low.equal(a.m_low);
    hkVector4fComparison cmp;
    cmp.setAnd(low, high);
    return cmp;
}

template <int N>
inline void hkSimdInt<N>::setFlipSign(const hkSimdInt<N> &a, const hkVector4fComparison &mask) {
    hkSimdInt<N> neg;
    neg.setNeg(a);
    setSelect(mask, neg, a);
}

template <int N>
inline void hkSimdInt<N>::setAdd(const hkSimdInt<N> &a, const hkSimdInt<N> &b) {
    const hkSimdInt<N / 2> highA = a.m_high;
    const hkSimdInt<N / 2> lowA = a.m_low;
    const hkSimdInt<N / 2> highB = b.m_high;
    const hkSimdInt<N / 2> lowB = b.m_low;
    hkSimdInt<N> low;
    hkSimdInt<N> high;
    hkSimdInt<N> highAndCarry;
    low.setUnsignedAdd(lowA, lowB);
    high.setUnsignedAdd(highA, highB);
    highAndCarry.setUnsignedAdd(high.m_low, low.m_high);
    m_low = low.m_low;
    m_high = highAndCarry.m_low;
}

template <int N>
inline void hkSimdInt<N>::setSub(const hkSimdInt<N> &a, const hkSimdInt<N> &b) {
    hkSimdInt<N> neg;
    neg.setNeg(b);
    setAdd(a, neg);
}

template <int N>
inline void hkSimdInt<N>::addMul(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b) {
    hkSimdInt<N> product;
    product.setMul(a, b);
    setAdd(*this, product);
}

template <int N>
inline void hkSimdInt<N>::subMul(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b) {
    hkSimdInt<N> product;
    product.setMul(a, b);
    setSub(*this, product);
}

template <int N>
inline int hkSimdInt<N>::countLeadingZeros() const {
    const int high = m_high.countLeadingZeros();
    const int low = m_low.countLeadingZeros();
    return high < N / 2 ? high : N / 2 + low;
}

template <int N>
template <int S>
inline void hkSimdInt<N>::setShiftLeft(const hkSimdInt<N> &a) {
    const int shift = S > N / 2 ? S - N / 2 : S;
    hkSimdInt<N> value = a;
    if (S > N / 2) {
        value.m_high = value.m_low;
        value.m_low.setZero();
    }
    hkSimdInt<N / 2> high;
    hkSimdInt<N / 2> over;
    high.template setShiftLeft<shift>(value.m_high);
    over.template setShiftRight<N / 2 - shift>(value.m_low);
    m_high.setOr(over, high);
    m_low.template setShiftLeft<shift>(value.m_low);
}

template <int N>
inline void hkSimdInt<N>::setShiftLeft(const hkSimdInt<N> &a, int shift) {
    hkSimdInt<N> value = a;
    const int rest = shift > N / 2 ? shift - N / 2 : shift;
    if (shift > rest) {
        value.m_high = value.m_low;
        value.m_low.setZero();
    }
    hkSimdInt<N / 2> over;
    hkSimdInt<N / 2> high;
    high.setShiftLeft(value.m_high, rest);
    over.setShiftRight(value.m_low, N / 2 - rest);
    m_high.setOr(over, high);
    m_low.setShiftLeft(value.m_low, rest);
}

template <int N>
template <int S>
inline void hkSimdInt<N>::setShiftRight(const hkSimdInt<N> &a) {
    const int shift = S > N / 2 ? S - N / 2 : S;
    hkVector4fComparison moreThanHalf;
    moreThanHalf.set(S > shift ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
    hkSimdInt<N / 2> zero;
    zero.setZero();
    hkSimdInt<N> value;
    value.m_low.setSelect(moreThanHalf, a.m_high, a.m_low);
    value.m_high.setSelect(moreThanHalf, zero, a.m_high);
    hkSimdInt<N / 2> low;
    hkSimdInt<N / 2> over;
    low.setShiftRight(value.m_low, shift);
    over.setShiftLeft(value.m_high, N / 2 - shift);
    m_low.setOr(low, over);
    m_high.setShiftRight(value.m_high, shift);
}

template <int N>
inline void hkSimdInt<N>::setShiftRight(const hkSimdInt<N> &a, int shift) {
    const int rest = shift > N / 2 ? shift - N / 2 : shift;
    hkVector4fComparison moreThanHalf;
    moreThanHalf.set(shift > rest ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
    hkSimdInt<N / 2> zero;
    zero.setZero();
    hkSimdInt<N> value;
    value.m_low.setSelect(moreThanHalf, a.m_high, a.m_low);
    value.m_high.setSelect(moreThanHalf, zero, a.m_high);
    hkSimdInt<N / 2> low;
    hkSimdInt<N / 2> over;
    low.setShiftRight(value.m_low, rest);
    over.setShiftLeft(value.m_high, N / 2 - rest);
    m_low.setOr(low, over);
    m_high.setShiftRight(value.m_high, rest);
}

// The four products of the halves: hh * 2^N + (hl + lh) * 2^(N / 2) + ll
template <>
inline void hkSimdInt<256>::setUnsignedMul(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    hkInt64Vector4 va;
    hkInt64Vector4 vb;
    va.loadXy(a);
    va.loadZw(a);
    vb.loadXy(b);
    vb.setPermutation<0x0110>(vb);
    hkInt64Vector4 product;
    hkSimdInt<128> ll;
    hkSimdInt<128> lh;
    hkSimdInt<128> hl;
    hkSimdInt<128> hh;
    product.setUnsignedMul_128<2>(va, vb);
    product.storeXy(ll);
    product.storeZw(lh);
    va.setPermutation<0x1032>(va);
    product.setUnsignedMul_128<2>(va, vb);
    product.storeXy(hl);
    product.storeZw(hh);

    hkSimdInt<128> high;
    hkSimdInt<128> t;
    high.setShiftRight<64>(hl);
    t.setShiftRight<64>(lh);
    high.setAdd(high, t);
    high.setAdd(hh, high);
    lh.setShiftLeft<64>(lh);
    lh.setShiftRight<64>(lh);
    hl.setShiftLeft<64>(hl);
    hl.setShiftRight<64>(hl);
    hkSimdInt<128> middle;
    middle.setAdd(lh, hl);
    t.setShiftRight<64>(ll);
    middle.setAdd(middle, t);
    t.setShiftRight<64>(middle);
    high.setAdd(high, t);
    ll.setShiftLeft<64>(ll);
    ll.setShiftRight<64>(ll);
    middle.setShiftLeft<64>(middle);
    ll.setOr(ll, middle);
    m_high = high;
    m_low = ll;
}

template <>
inline void hkSimdInt<256>::setUnsignedMul(const hkSimdInt<128> &a, __int64 b) {
    hkInt64Vector4 va;
    hkInt64Vector4 vb;
    va.loadXy(a);
    vb.setAll(b);
    va.setPermutation<0x0110>(va);
    hkInt64Vector4 product;
    hkSimdInt<128> low;
    hkSimdInt<128> high;
    product.setUnsignedMul_128<2>(va, vb);
    product.storeXy(low);
    product.storeZw(high);

    hkSimdInt<128> top;
    top.setShiftRight<64>(high);
    high.setShiftLeft<64>(high);
    high.setShiftRight<64>(high);
    hkSimdInt<128> middle;
    middle.setShiftRight<64>(low);
    middle.setAdd(high, middle);
    hkSimdInt<128> carry;
    carry.setShiftRight<64>(middle);
    top.setAdd(top, carry);
    low.setShiftLeft<64>(low);
    low.setShiftRight<64>(low);
    middle.setShiftLeft<64>(middle);
    low.setOr(low, middle);
    m_high = top;
    m_low = low;
}

template <>
inline void hkSimdInt<512>::setUnsignedMul(const hkSimdInt<256> &a, const hkSimdInt<256> &b) {
    const hkSimdInt<128> highA = a.m_high;
    const hkSimdInt<128> lowA = a.m_low;
    const hkSimdInt<128> highB = b.m_high;
    const hkSimdInt<128> lowB = b.m_low;
    hkSimdInt<256> ll;
    hkSimdInt<256> hl;
    hkSimdInt<256> lh;
    hkSimdInt<256> hh;
    ll.setUnsignedMul(lowA, lowB);
    hl.setUnsignedMul(highA, lowB);
    lh.setUnsignedMul(lowA, highB);
    hh.setUnsignedMul(highA, highB);

    hkSimdInt<256> high;
    hkSimdInt<256> t;
    hkSimdInt<256> u;
    t.setShiftRight<128>(hl);
    u.setShiftRight<128>(lh);
    high.setAdd(t, u);
    high.setAdd(hh, high);
    lh.setShiftLeft<128>(lh);
    lh.setShiftRight<128>(lh);
    hl.setShiftLeft<128>(hl);
    hl.setShiftRight<128>(hl);
    hkSimdInt<256> middle;
    middle.setAdd(lh, hl);
    t.setShiftRight<128>(ll);
    middle.setAdd(middle, t);
    t.setShiftRight<128>(middle);
    high.setAdd(high, t);
    ll.setShiftLeft<128>(ll);
    ll.setShiftRight<128>(ll);
    middle.setShiftLeft<128>(middle);
    ll.setOr(ll, middle);
    m_high = high;
    m_low = ll;
}

template <int N>
inline void hkSimdInt<N>::setMul(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b) {
    hkSimdInt<N / 2> absA;
    hkSimdInt<N / 2> absB;
    absA.setAbs(a);
    absB.setAbs(b);
    hkSimdInt<N> product;
    product.setUnsignedMul(absA, absB);

    // Negative if one is negative and the other one positive
    const hkVector4fComparison negA = a.lessZero();
    const hkVector4fComparison negB = b.lessZero();
    hkVector4fComparison notPositiveA;
    hkVector4fComparison notPositiveB;
    notPositiveA.setOr(a.equalZero(), negA);
    notPositiveB.setOr(b.equalZero(), negB);
    hkVector4fComparison onlyA;
    hkVector4fComparison onlyB;
    onlyA.setAndNot(negA, notPositiveB);
    onlyB.setAndNot(negB, notPositiveA);
    onlyA.setOr(onlyA, onlyB);
    setFlipSign(product, onlyA);
}

template <int N>
inline void hkSimdInt<N>::setMul(const hkSimdInt<N / 2> &a, __int64 b) {
    hkSimdInt<N / 2> absA;
    absA.setAbs(a);
    const __int64 absB = hkMath::abs(b);
    hkSimdInt<N> product;
    product.setUnsignedMul(absA, absB);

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
    onlyA.setOr(onlyA, onlyB);
    setFlipSign(product, onlyA);
}

// The same, with what does not fit cut off.
template <int N>
inline void hkSimdInt<N>::setUnsignedMul(const hkSimdInt<N> &a, const hkSimdInt<N> &b) {
    hkSimdInt<N> ll;
    hkSimdInt<N> hl;
    hkSimdInt<N> lh;
    ll.setUnsignedMul(a.m_low, b.m_low);
    hl.setUnsignedMul(a.m_high, b.m_low);
    lh.setUnsignedMul(a.m_low, b.m_high);

    hkSimdInt<N> t;
    hkSimdInt<N> u;
    t.template setShiftLeft<N / 2>(lh);
    t.template setShiftRight<N / 2>(t);
    u.template setShiftLeft<N / 2>(hl);
    u.template setShiftRight<N / 2>(u);
    hkSimdInt<N> middle;
    middle.setAdd(t, u);
    t.template setShiftRight<N / 2>(ll);
    middle.setAdd(middle, t);
    u.template setShiftLeft<N / 2>(ll);
    u.template setShiftRight<N / 2>(u);
    t.template setShiftLeft<N / 2>(middle);
    t.setOr(t, u);
    *this = t;
}

template <int N>
inline void hkSimdInt<N>::setUnsignedAdd(const hkSimdInt<N / 2> &a, const hkSimdInt<N / 2> &b) {
    hkSimdInt<N / 2> low;
    hkSimdInt<N / 2> high;
    hkSimdInt<N / 2> middle;
    hkSimdInt<N / 2> carry;
    low.setUnsignedAdd(a.m_low, b.m_low);
    high.setUnsignedAdd(a.m_high, b.m_high);
    middle.setUnsignedAdd(high.m_low, low.m_high);
    carry.setUnsignedAdd(high.m_high, middle.m_high);
    m_low.m_low = low.m_low;
    m_low.m_high = middle.m_low;
    m_high.m_low = carry.m_low;
    m_high.m_high.setZero();
}

// Takes away multiples of b, which are too small by the bits under its highest one, as long as that leaves something above them.
inline void hkSimdInt<128>::setUnsignedDiv(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    const int numBits = 127 - b.countLeadingZeros();
    hkSimdInt<128> mask;
    mask.setFromInt32(-1);
    mask.setShiftLeft(mask, numBits + 1);
    hkSimdInt<128> above;
    above.setAnd(a, mask);
    hkSimdInt<128> quotient;
    quotient.setZero();
    hkSimdInt<128> remainder = a;
    while (!above.equalZero().anyIsSet()) {
        hkSimdInt<128> part;
        part.setShiftRight(remainder, numBits + 1);
        quotient.setAdd(quotient, part);
        hkSimdInt<256> product;
        product.setUnsignedMul(b, part);
        remainder.setSub(remainder, product.m_low);
        above.setAnd(remainder, mask);
    }

    hkSimdInt<128> minusB;
    minusB.setNeg(b);
    remainder.setAdd(remainder, minusB);
    while (!remainder.lessZero().anyIsSet()) {
        quotient.increment();
        remainder.setAdd(remainder, minusB);
    }
    *this = quotient;
}

template <int N>
inline void hkSimdInt<N>::computeUnsignedDivMod(const hkSimdInt<N> &numerator, const hkSimdInt<N> &denominator, hkSimdInt<N> &quotient,
                                                hkSimdInt<N> &remainder) {
    const int numBits = N - 1 - denominator.countLeadingZeros();
    hkSimdInt<N> mask;
    mask.setFromInt32(-1);
    mask.setShiftLeft(mask, numBits + 1);
    hkSimdInt<N> above;
    above.setAnd(numerator, mask);
    hkSimdInt<N> q;
    q.setZero();
    hkSimdInt<N> r = numerator;
    while (!above.equalZero().anyIsSet()) {
        hkSimdInt<N> part;
        part.setShiftRight(r, numBits + 1);
        q.setAdd(q, part);
        part.setUnsignedMul(denominator, part);
        r.setSub(r, part);
        above.setAnd(r, mask);
    }

    hkSimdInt<N> minusDenominator;
    minusDenominator.setNeg(denominator);
    remainder = r;
    r.setAdd(r, minusDenominator);
    while (!r.lessZero().anyIsSet()) {
        q.increment();
        remainder = r;
        r.setAdd(r, minusDenominator);
    }
    quotient = q;
}

// -1, 0 or 1. The signs and zeros decide if they can, otherwise the quotients, and if they are equal the remainders, upside down.
template <int N>
inline int hkSimdInt<N>::compareFractions(const hkSimdInt<N> &numA, const hkSimdInt<N> &denA, const hkSimdInt<N> &numB,
                                          const hkSimdInt<N> &denB) {
    hkVector4fComparison negA;
    hkVector4fComparison negB;
    negA.setXor(numA.lessZero(), denA.lessZero());
    negB.setXor(numB.lessZero(), denB.lessZero());
    hkVector4fComparison cmpA;
    hkVector4fComparison cmpB;
    cmpA.setSelect<hkVector4ComparisonMask::MASK_X>(negA, numA.equalZero());
    cmpB.setSelect<hkVector4ComparisonMask::MASK_Z>(negB, numB.equalZero());
    cmpA.setSelect<hkVector4ComparisonMask::MASK_XY>(cmpA, cmpB);
    const int signs = cmpA.getMask();
    const int bySign = (0x5252ae03 >> (signs * 2)) & 3;
    if (bySign != 3) {
        return bySign - 1;
    }

    int flip = signs == (hkVector4ComparisonMask::MASK_X | hkVector4ComparisonMask::MASK_Z);
    hkSimdInt<N> nA;
    hkSimdInt<N> dA;
    hkSimdInt<N> nB;
    hkSimdInt<N> dB;
    nA.setAbs(numA);
    dA.setAbs(denA);
    nB.setAbs(numB);
    dB.setAbs(denB);
    for (;;) {
        hkSimdInt<N> quotA;
        hkSimdInt<N> quotB;
        hkSimdInt<N> remA;
        hkSimdInt<N> remB;
        computeUnsignedDivMod(nA, dA, quotA, remA);
        computeUnsignedDivMod(nB, dB, quotB, remB);
        hkSimdInt<N> diff;
        diff.setSub(quotA, quotB);
        if (!diff.equalZero().anyIsSet()) {
            const int result = diff.lessZero().anyIsSet() ? -1 : 1;
            return flip ? -result : result;
        }

        hkVector4fComparison zero;
        zero.setSelect<hkVector4ComparisonMask::MASK_X>(remA.equalZero(), remB.equalZero());
        // The original table gives 0, not 1, if only the second division has no remainder: 7/2 and 3/1 count as equal.
        const int byRemainder = ((0x53 >> ((zero.getMask() & 3) * 2)) & 3) - 1;
        if (byRemainder != 2) {
            return flip ? -byRemainder : byRemainder;
        }
        flip = 1 - flip;
        nA = dA;
        dA = remA;
        nB = dB;
        dB = remB;
    }
}

template <int N>
inline int hkSimdInt<N>::computeDiv32(const hkSimdInt<N> &numerator, const hkSimdInt<N> &denominator) {
    hkSimdInt<N> remainder;
    hkSimdInt<N> divisor;
    remainder.setAbs(numerator);
    divisor.setAbs(denominator);
    const int numBits = N - 1 - divisor.countLeadingZeros();
    hkSimdInt<N> mask;
    mask.setFromInt32(-1);
    mask.setShiftLeft(mask, numBits + 1);
    hkSimdInt<N> above;
    above.setAnd(remainder, mask);
    int quotient = 0;
    while (!above.equalZero().anyIsSet()) {
        hkSimdInt<N> part;
        part.setShiftRight(remainder, numBits + 1);
        const int part32 = part.m_low.template getWord<0>();
        quotient += part32;
        hkSimdInt<N> product;
        product.setUnsignedMul(divisor, part32);
        remainder.setSub(remainder, product);
        above.setAnd(remainder, mask);
    }

    hkSimdInt<N> minusDivisor;
    minusDivisor.setNeg(divisor);
    remainder.setAdd(remainder, minusDivisor);
    while (!remainder.lessZero().anyIsSet()) {
        quotient++;
        remainder.setAdd(remainder, minusDivisor);
    }

    const hkVector4fComparison negN = numerator.lessZero();
    const hkVector4fComparison negD = denominator.lessZero();
    hkVector4fComparison notPositiveN;
    hkVector4fComparison notPositiveD;
    notPositiveN.setOr(numerator.equalZero(), negN);
    notPositiveD.setOr(denominator.equalZero(), negD);
    hkVector4fComparison onlyN;
    hkVector4fComparison onlyD;
    onlyN.setAndNot(negN, notPositiveD);
    onlyD.setAndNot(negD, notPositiveN);
    onlyN.setOr(onlyN, onlyD);
    const int negative = onlyN.getMask() & 1;
    return (1 - negative * 2) * quotient;
}
