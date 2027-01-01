#pragma once

inline void hkSimdInt<128>::setFromInt32(int i) {
    const __m128i v = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(&i)));
    const __m128i sign = _mm_slli_si128(_mm_srai_epi32(_mm_shuffle_epi32(v, 0), 31), 4);
    m_quad = _mm_or_si128(sign, v);
}

inline void hkSimdInt<128>::setZero() {
    m_quad = _mm_setzero_si128();
}

inline void hkSimdInt<128>::setFromInt64(__int64 i) {
    const __int64 sign = i >> 63;
    m_quad = _mm_unpacklo_epi64(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(&i)), _mm_loadl_epi64(reinterpret_cast<const __m128i *>(&sign)));
}

inline void hkSimdInt<128>::setFromUint64(unsigned __int64 i) {
    m_quad = _mm_unpacklo_epi64(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(&i)), _mm_setzero_si128());
}

// The halves are added on their own. There is a carry into the high one if the low sum is less than what went in, which SSE2
// only compares as signed numbers of 32 bits.
inline void hkSimdInt<128>::setAdd(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    const __m128i sum = _mm_add_epi64(b.m_quad, a.m_quad);
    const __m128i y = _mm_xor_si128(sum, _mm_set1_epi32(0x80000000));
    const __m128i x = _mm_xor_si128(a.m_quad, _mm_set1_epi32(0x80000000));
    const __m128i greater = _mm_cmpgt_epi32(x, y);
    const __m128i less = _mm_cmpgt_epi32(y, x);
    const __m128i greater64 = _mm_or_si128(_mm_shuffle_epi32(greater, _MM_SHUFFLE(2, 3, 0, 1)), greater);
    const __m128i carry = _mm_srli_epi64(_mm_andnot_si128(_mm_shuffle_epi32(less, _MM_SHUFFLE(3, 3, 1, 1)), greater64), 63);
    m_quad = _mm_add_epi64(sum, _mm_slli_si128(carry, 8));
}

inline void hkSimdInt<128>::increment() {
    const __m128i signMask = _mm_set1_epi32(0x80000000);
    const __m128i one = _mm_srli_epi32(_mm_srli_si128(signMask, 12), 31);
    const __m128i sum = _mm_add_epi64(m_quad, one);
    const __m128i y = _mm_xor_si128(sum, signMask);
    const __m128i x = _mm_xor_si128(m_quad, signMask);
    const __m128i greater = _mm_cmpgt_epi32(x, y);
    const __m128i less = _mm_cmpgt_epi32(y, x);
    const __m128i greater64 = _mm_or_si128(_mm_shuffle_epi32(greater, _MM_SHUFFLE(2, 3, 0, 1)), greater);
    const __m128i carry = _mm_srli_epi64(_mm_andnot_si128(_mm_shuffle_epi32(less, _MM_SHUFFLE(3, 3, 1, 1)), greater64), 63);
    m_quad = _mm_add_epi64(sum, _mm_slli_si128(carry, 8));
}

template <>
inline const hkVector4fComparison hkSimdInt<128>::lessZero<hkVector4fComparison>() const {
    hkVector4fComparison cmp;
    cmp.m_mask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_srai_epi32(m_quad, 31), _MM_SHUFFLE(3, 3, 3, 3)));
    return cmp;
}

template <>
inline const hkVector4dComparison hkSimdInt<128>::lessZero<hkVector4dComparison>() const {
    hkVector4dComparison cmp;
    const __m128i mask = _mm_shuffle_epi32(_mm_srai_epi32(m_quad, 31), _MM_SHUFFLE(3, 3, 3, 3));
    cmp.m_mask.xy = cmp.m_mask.zw = _mm_castsi128_pd(mask);
    return cmp;
}

inline const hkVector4fComparison hkSimdInt<128>::lessZero() const {
    return lessZero<hkVector4fComparison>();
}

template <>
inline const hkVector4fComparison hkSimdInt<128>::equalZero<hkVector4fComparison>() const {
    hkVector4fComparison cmp;
    cmp.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad, _mm_setzero_si128()));
    return cmp.horizontalAnd<4>();
}

template <>
inline const hkVector4dComparison hkSimdInt<128>::equalZero<hkVector4dComparison>() const {
    hkVector4fComparison cmpF;
    cmpF.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad, _mm_setzero_si128()));
    hkVector4dComparison cmp;
    cmp.m_mask.xy = cmp.m_mask.zw = _mm_castps_pd(cmpF.horizontalAnd<4>().m_mask);
    return cmp;
}

inline const hkVector4fComparison hkSimdInt<128>::equalZero() const {
    return equalZero<hkVector4fComparison>();
}

inline const hkVector4fComparison hkSimdInt<128>::equal(const hkSimdInt<128> &a) const {
    hkVector4fComparison cmp;
    cmp.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad, a.m_quad));
    return cmp.horizontalAnd<4>();
}

inline void hkSimdInt<128>::setSelect(const hkVector4fComparison &comp, const hkSimdInt<128> &trueValue, const hkSimdInt<128> &falseValue) {
    const __m128i mask = _mm_castps_si128(comp.m_mask);
    m_quad = _mm_or_si128(_mm_and_si128(trueValue.m_quad, mask), _mm_andnot_si128(mask, falseValue.m_quad));
}

inline void hkSimdInt<128>::setAnd(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    m_quad = _mm_and_si128(a.m_quad, b.m_quad);
}

inline void hkSimdInt<128>::setOr(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    m_quad = _mm_or_si128(a.m_quad, b.m_quad);
}

inline void hkSimdInt<128>::setXor(const hkSimdInt<128> &a, const hkSimdInt<128> &b) {
    m_quad = _mm_xor_si128(a.m_quad, b.m_quad);
}

inline void hkSimdInt<128>::setNot(const hkSimdInt<128> &a) {
    m_quad = _mm_andnot_si128(a.m_quad, _mm_set1_epi32(-1));
}

// Whole bytes.
template <> inline void hkSimdInt<128>::setShiftLeft<0>(const hkSimdInt<128> &a) { m_quad = a.m_quad; }
template <> inline void hkSimdInt<128>::setShiftLeft<8>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 1); }
template <> inline void hkSimdInt<128>::setShiftLeft<16>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 2); }
template <> inline void hkSimdInt<128>::setShiftLeft<24>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 3); }
template <> inline void hkSimdInt<128>::setShiftLeft<32>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 4); }
template <> inline void hkSimdInt<128>::setShiftLeft<40>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 5); }
template <> inline void hkSimdInt<128>::setShiftLeft<48>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 6); }
template <> inline void hkSimdInt<128>::setShiftLeft<56>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 7); }
template <> inline void hkSimdInt<128>::setShiftLeft<64>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 8); }
template <> inline void hkSimdInt<128>::setShiftLeft<72>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 9); }
template <> inline void hkSimdInt<128>::setShiftLeft<80>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 10); }
template <> inline void hkSimdInt<128>::setShiftLeft<88>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 11); }
template <> inline void hkSimdInt<128>::setShiftLeft<96>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 12); }
template <> inline void hkSimdInt<128>::setShiftLeft<104>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 13); }
template <> inline void hkSimdInt<128>::setShiftLeft<112>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 14); }
template <> inline void hkSimdInt<128>::setShiftLeft<120>(const hkSimdInt<128> &a) { m_quad = _mm_slli_si128(a.m_quad, 15); }
template <> inline void hkSimdInt<128>::setShiftLeft<128>(const hkSimdInt<128> &a) { setZero(); }

template <int S>
inline void hkSimdInt<128>::setShiftLeft(const hkSimdInt<128> &a) {
    const __m128i bytes = _mm_slli_si128(a.m_quad, S / 8);
    const __m128i over = _mm_srli_epi64(bytes, 64 - S % 8);
    const __m128i overHigh = _mm_castps_si128(_mm_shuffle_ps(_mm_setzero_ps(), _mm_castsi128_ps(over), _MM_SHUFFLE(1, 0, 1, 0)));
    m_quad = _mm_or_si128(overHigh, _mm_slli_epi64(bytes, S % 8));
}

template <> inline void hkSimdInt<128>::setShiftRight<0, 1>(const hkSimdInt<128> &a) { m_quad = a.m_quad; }
template <> inline void hkSimdInt<128>::setShiftRight<8, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 1); }
template <> inline void hkSimdInt<128>::setShiftRight<16, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 2); }
template <> inline void hkSimdInt<128>::setShiftRight<24, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 3); }
template <> inline void hkSimdInt<128>::setShiftRight<32, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 4); }
template <> inline void hkSimdInt<128>::setShiftRight<40, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 5); }
template <> inline void hkSimdInt<128>::setShiftRight<48, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 6); }
template <> inline void hkSimdInt<128>::setShiftRight<56, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 7); }
template <> inline void hkSimdInt<128>::setShiftRight<64, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 8); }
template <> inline void hkSimdInt<128>::setShiftRight<72, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 9); }
template <> inline void hkSimdInt<128>::setShiftRight<80, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 10); }
template <> inline void hkSimdInt<128>::setShiftRight<88, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 11); }
template <> inline void hkSimdInt<128>::setShiftRight<96, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 12); }
template <> inline void hkSimdInt<128>::setShiftRight<104, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 13); }
template <> inline void hkSimdInt<128>::setShiftRight<112, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 14); }
template <> inline void hkSimdInt<128>::setShiftRight<120, 1>(const hkSimdInt<128> &a) { m_quad = _mm_srli_si128(a.m_quad, 15); }
template <> inline void hkSimdInt<128>::setShiftRight<128, 1>(const hkSimdInt<128> &a) { setZero(); }

namespace hkSimdInt128Impl {

template <int S, int UNSIGNED>
struct Shr {
    static void shr(const hkSimdInt<128> &a, hkSimdInt<128> &out);
};

template <int S>
struct Shr<S, 1> {
    static inline void shr(const hkSimdInt<128> &a, hkSimdInt<128> &out) {
        const __m128i bytes = _mm_srli_si128(a.m_quad, S / 8);
        const __m128i over = _mm_slli_epi64(bytes, 64 - S % 8);
        const __m128i overLow = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(over), _mm_setzero_ps(), _MM_SHUFFLE(1, 0, 3, 2)));
        out.m_quad = _mm_or_si128(overLow, _mm_srli_epi64(bytes, S % 8));
    }
};

template <int S>
struct Shr<S, 0> {
    static inline void shr(const hkSimdInt<128> &a, hkSimdInt<128> &out) {
        hkSimdInt<128> shifted;
        shifted.setShiftRight<S, 1>(a);
        hkSimdInt<128> sign;
        sign.m_quad = _mm_srai_epi32(_mm_shuffle_epi32(a.m_quad, _MM_SHUFFLE(3, 3, 3, 3)), 31);
        sign.setShiftLeft<128 - S>(sign);
        out.setOr(sign, shifted);
    }
};

}  // namespace hkSimdInt128Impl

template <int S, int UNSIGNED>
inline void hkSimdInt<128>::setShiftRight(const hkSimdInt<128> &a) {
    hkSimdInt128Impl::Shr<S, UNSIGNED>::shr(a, *this);
}

template <int S>
inline void hkSimdInt<128>::setShiftRight(const hkSimdInt<128> &a) {
    setShiftRight<S, 1>(a);
}

template <int I>
inline int hkSimdInt<128>::getWord() const {
    return I == 0 ? _mm_cvtsi128_si32(m_quad) : reinterpret_cast<const int *>(&m_quad)[I];
}

template <int I>
inline __int64 hkSimdInt<128>::getDoubleWord() const {
    return reinterpret_cast<const __int64 *>(&m_quad)[I];
}

inline int hkSimdInt<128>::countLeadingZeros() const {
    const int high = hkMath::countLeadingZeros<unsigned __int64>(getDoubleWord<1>());
    const int low = hkMath::countLeadingZeros<unsigned __int64>(getDoubleWord<0>());
    return high + (high >> 6) * low;
}

inline int hkSimdInt<128>::countTrailingZeros() const {
    const int high = hkMath::countTrailingZeros<unsigned __int64>(getDoubleWord<1>());
    const int low = hkMath::countTrailingZeros<unsigned __int64>(getDoubleWord<0>());
    return low + (low < 64 ? 0 : high);
}
