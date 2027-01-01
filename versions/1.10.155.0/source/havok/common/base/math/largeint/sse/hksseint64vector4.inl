#pragma once

inline void hkInt64Vector4::setAll(__int64 v) {
    const int low = static_cast<int>(v);
    const int high = static_cast<int>(v >> 32);
    m_quad.xy = _mm_set_epi32(high, low, high, low);
    m_quad.zw = m_quad.xy;
}

inline void hkInt64Vector4::setZero() {
    m_quad.xy = _mm_setzero_si128();
    m_quad.zw = _mm_setzero_si128();
}

inline void hkInt64Vector4::set(__int64 x, __int64 y, __int64 z, __int64 w) {
    __declspec(align(16)) const __int64 v[4] = {x, y, z, w};
    m_quad.xy = _mm_load_si128(reinterpret_cast<const __m128i *>(&v[0]));
    m_quad.zw = _mm_load_si128(reinterpret_cast<const __m128i *>(&v[2]));
}

template <>
inline void hkInt64Vector4::setComponent<0>(__int64 v) {
    const __m128i quad = _mm_unpacklo_epi64(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(&v)), _mm_setzero_si128());
    m_quad.xy = _mm_castpd_si128(_mm_move_sd(_mm_castsi128_pd(m_quad.xy), _mm_castsi128_pd(quad)));
}

template <>
inline void hkInt64Vector4::setComponent<1>(__int64 v) {
    const __m128i quad = _mm_unpacklo_epi64(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(&v)), _mm_setzero_si128());
    m_quad.xy = _mm_unpacklo_epi64(m_quad.xy, quad);
}

template <>
inline void hkInt64Vector4::setComponent<2>(__int64 v) {
    const __m128i quad = _mm_unpacklo_epi64(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(&v)), _mm_setzero_si128());
    m_quad.zw = _mm_castpd_si128(_mm_move_sd(_mm_castsi128_pd(m_quad.zw), _mm_castsi128_pd(quad)));
}

template <>
inline void hkInt64Vector4::setComponent<3>(__int64 v) {
    const __m128i quad = _mm_unpacklo_epi64(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(&v)), _mm_setzero_si128());
    m_quad.zw = _mm_unpacklo_epi64(m_quad.zw, quad);
}

inline void hkInt64Vector4::setSub(const hkInt64Vector4 &a, const hkInt64Vector4 &b) {
    m_quad.xy = _mm_sub_epi64(a.m_quad.xy, b.m_quad.xy);
    m_quad.zw = _mm_sub_epi64(a.m_quad.zw, b.m_quad.zw);
}

template <>
inline const hkVector4fComparison hkInt64Vector4::lessZero<hkVector4fComparison>() const {
    const __m128i xy = _mm_srai_epi32(m_quad.xy, 31);
    const __m128i zw = _mm_srai_epi32(m_quad.zw, 31);
    return hkVector4fComparison::convert(_mm_shuffle_ps(_mm_castsi128_ps(xy), _mm_castsi128_ps(zw), _MM_SHUFFLE(3, 1, 3, 1)));
}

template <>
inline const hkVector4dComparison hkInt64Vector4::lessZero<hkVector4dComparison>() const {
    const __m128i xy = _mm_srai_epi32(m_quad.xy, 31);
    const __m128i zw = _mm_srai_epi32(m_quad.zw, 31);
    hkVector4dComparison cmp;
    cmp.m_mask.xy = _mm_castsi128_pd(_mm_shuffle_epi32(xy, _MM_SHUFFLE(3, 3, 1, 1)));
    cmp.m_mask.zw = _mm_castsi128_pd(_mm_shuffle_epi32(zw, _MM_SHUFFLE(3, 3, 1, 1)));
    return cmp;
}

inline const hkVector4fComparison hkInt64Vector4::lessZero() const {
    return lessZero<hkVector4fComparison>();
}

inline const hkVector4fComparison hkInt64Vector4::equalZero() const {
    const __m128i zero = _mm_setzero_si128();
    const __m128 xy = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.xy, zero));
    const __m128 zw = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.zw, zero));
    const __m128 low = _mm_shuffle_ps(xy, zw, _MM_SHUFFLE(2, 0, 2, 0));
    const __m128 high = _mm_shuffle_ps(xy, zw, _MM_SHUFFLE(3, 1, 3, 1));
    return hkVector4fComparison::convert(_mm_and_ps(high, low));
}

inline const hkVector4fComparison hkInt64Vector4::equal(const hkInt64Vector4 &a) const {
    const __m128 xy = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.xy, a.m_quad.xy));
    const __m128 zw = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.zw, a.m_quad.zw));
    const __m128 low = _mm_shuffle_ps(xy, zw, _MM_SHUFFLE(2, 0, 2, 0));
    const __m128 high = _mm_shuffle_ps(xy, zw, _MM_SHUFFLE(3, 1, 3, 1));
    return hkVector4fComparison::convert(_mm_and_ps(high, low));
}

template <int N>
inline void hkInt64Vector4::setNeg(const hkInt64Vector4 &a) {
    const __m128i zero = _mm_setzero_si128();
    m_quad.xy = _mm_sub_epi64(zero, a.m_quad.xy);
    m_quad.zw = _mm_sub_epi64(zero, a.m_quad.zw);
}

inline void hkInt64Vector4::setAnd(const hkInt64Vector4 &a, const hkInt64Vector4 &b) {
    m_quad.xy = _mm_and_si128(a.m_quad.xy, b.m_quad.xy);
    m_quad.zw = _mm_and_si128(a.m_quad.zw, b.m_quad.zw);
}

inline void hkInt64Vector4::setSelect(const hkVector4fComparison &comp, const hkInt64Vector4 &trueValue, const hkInt64Vector4 &falseValue) {
    const __m128i mask = _mm_castps_si128(comp.m_mask);
    const __m128i xy = _mm_unpacklo_epi32(mask, mask);
    const __m128i zw = _mm_unpackhi_epi32(mask, mask);
    m_quad.xy = _mm_or_si128(_mm_andnot_si128(xy, falseValue.m_quad.xy), _mm_and_si128(xy, trueValue.m_quad.xy));
    m_quad.zw = _mm_or_si128(_mm_andnot_si128(zw, falseValue.m_quad.zw), _mm_and_si128(zw, trueValue.m_quad.zw));
}

template <int S>
inline void hkInt64Vector4::setShiftLeft(const hkInt64Vector4 &a) {
    m_quad.xy = _mm_slli_epi64(a.m_quad.xy, S);
    m_quad.zw = _mm_slli_epi64(a.m_quad.zw, S);
}

inline void hkInt64Vector4::setShiftLeft(const hkInt64Vector4 &a, int shift) {
    m_quad.xy = _mm_slli_epi64(a.m_quad.xy, shift);
    m_quad.zw = _mm_slli_epi64(a.m_quad.zw, shift);
}

namespace hkInt64Vector4Impl {

template <int UNSIGNED>
struct Shr {
    static void shr(const hkInt64Vector4 &a, hkInt64Vector4 &out, int shift);
};

template <>
inline void Shr<1>::shr(const hkInt64Vector4 &a, hkInt64Vector4 &out, int shift) {
    out.m_quad.xy = _mm_srli_epi64(a.m_quad.xy, shift);
    out.m_quad.zw = _mm_srli_epi64(a.m_quad.zw, shift);
}

template <>
inline void Shr<0>::shr(const hkInt64Vector4 &a, hkInt64Vector4 &out, int shift) {
    const __m128i xy = _mm_srli_epi64(a.m_quad.xy, shift);
    const __m128i zw = _mm_srli_epi64(a.m_quad.zw, shift);
    const __m128i signXy = _mm_srai_epi32(_mm_shuffle_epi32(a.m_quad.xy, _MM_SHUFFLE(3, 3, 1, 1)), 31);
    const __m128i signZw = _mm_srai_epi32(_mm_shuffle_epi32(a.m_quad.zw, _MM_SHUFFLE(3, 3, 1, 1)), 31);
    out.m_quad.xy = _mm_or_si128(_mm_slli_epi64(signXy, 64 - shift), xy);
    out.m_quad.zw = _mm_or_si128(_mm_slli_epi64(signZw, 64 - shift), zw);
}

// The products of two numbers of 64 bits and two of 32, which are in the lower halves of b. Each has 96 bits.
static inline void vec2x64_mul_32(const __m128i &a, const __m128i &b, __m128i &out0, __m128i &out1) {
    const __m128i mask0 = _mm_mul_epu32(b, a);
    const __m128i highA = _mm_srli_epi64(a, 32);
    const __m128i mask1 = _mm_mul_epu32(highA, b);
    const __m128i word0 = _mm_srli_epi64(_mm_slli_epi64(mask0, 32), 32);
    const __m128i sum = _mm_add_epi64(_mm_srli_epi64(_mm_slli_epi64(mask1, 32), 32), _mm_srli_epi64(mask0, 32));
    const __m128i low = _mm_or_si128(word0, _mm_slli_epi64(sum, 32));
    const __m128i high = _mm_add_epi64(_mm_srli_epi64(sum, 32), _mm_srli_epi64(mask1, 32));
    out1 = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(low), _mm_castsi128_ps(high), _MM_SHUFFLE(3, 2, 3, 2)));
    out0 = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(low), _mm_castsi128_ps(high), _MM_SHUFFLE(1, 0, 1, 0)));
}

static inline __m128i vec2x64_mul_32_ret64(const __m128i &a, const __m128i &b) {
    const __m128i mask0 = _mm_mul_epu32(b, a);
    const __m128i highA = _mm_srli_epi64(a, 32);
    const __m128i mask1 = _mm_mul_epu32(highA, b);
    const __m128i word0 = _mm_srli_epi64(_mm_slli_epi64(mask0, 32), 32);
    const __m128i sum = _mm_add_epi64(_mm_srli_epi64(mask0, 32), _mm_srli_epi64(_mm_slli_epi64(mask1, 32), 32));
    return _mm_or_si128(_mm_slli_epi64(sum, 32), word0);
}

// The signs decide if they differ, otherwise the difference does.
static inline __m128i vec2x64_max(const __m128i &a, const __m128i &b) {
    const __m128i negA = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), _MM_SHUFFLE(3, 3, 1, 1));
    const __m128i negB = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), _MM_SHUFFLE(3, 3, 1, 1));
    const __m128i signsDiffer = _mm_xor_si128(negB, negA);
    const __m128i less = _mm_shuffle_epi32(_mm_srai_epi32(_mm_sub_epi64(a, b), 31), _MM_SHUFFLE(3, 3, 1, 1));
    const __m128i bySign = _mm_or_si128(_mm_andnot_si128(negA, a), _mm_and_si128(b, negA));
    const __m128i byDifference = _mm_or_si128(_mm_andnot_si128(less, a), _mm_and_si128(b, less));
    return _mm_or_si128(_mm_andnot_si128(signsDiffer, byDifference), _mm_and_si128(bySign, signsDiffer));
}

}  // namespace hkInt64Vector4Impl

template <int S, int UNSIGNED>
inline void hkInt64Vector4::setShiftRight(const hkInt64Vector4 &a) {
    if (UNSIGNED) {
        m_quad.xy = _mm_srli_epi64(a.m_quad.xy, S);
        m_quad.zw = _mm_srli_epi64(a.m_quad.zw, S);
    } else {
        const __m128i signXy = _mm_srai_epi32(_mm_shuffle_epi32(a.m_quad.xy, _MM_SHUFFLE(3, 3, 1, 1)), 31);
        const __m128i signZw = _mm_srai_epi32(_mm_shuffle_epi32(a.m_quad.zw, _MM_SHUFFLE(3, 3, 1, 1)), 31);
        const __m128i xy = _mm_or_si128(_mm_slli_epi64(signXy, 64 - S), _mm_srli_epi64(a.m_quad.xy, S));
        const __m128i zw = _mm_or_si128(_mm_slli_epi64(signZw, 64 - S), _mm_srli_epi64(a.m_quad.zw, S));
        m_quad.xy = xy;
        m_quad.zw = zw;
    }
}

template <int S>
inline void hkInt64Vector4::setShiftRight(const hkInt64Vector4 &a) {
    setShiftRight<S, 1>(a);
}

template <int UNSIGNED>
inline void hkInt64Vector4::setShiftRight(const hkInt64Vector4 &a, int shift) {
    hkInt64Vector4Impl::Shr<UNSIGNED>::shr(a, *this, shift);
}

template <>
inline const hkSimdInt<128> hkInt64Vector4::dot<3>(const hkIntVector &a) const {
    // A product is negative if one is negative and the other one positive.
    const hkVector4fComparison neg = lessZero();
    const hkVector4fComparison negA = a.lessZeroS32();
    hkVector4fComparison notPositive;
    hkVector4fComparison notPositiveA;
    notPositive.setOr(equalZero(), neg);
    notPositiveA.setOr(a.equalZeroS32(), negA);
    hkVector4fComparison flip;
    hkVector4fComparison flipA;
    flip.setAndNot(neg, notPositiveA);
    flipA.setAndNot(negA, notPositive);
    flip.setOr(flip, flipA);

    hkInt64Vector4 absolute;
    absolute.setFlipSign(*this, neg);
    hkIntVector absoluteA;
    absoluteA.setAbsS32(a);
    const __m128i xy = _mm_shuffle_epi32(absoluteA.m_quad, _MM_SHUFFLE(1, 1, 0, 0));
    const __m128i zw = _mm_shuffle_epi32(absoluteA.m_quad, _MM_SHUFFLE(3, 3, 2, 2));
    hkInt128Vector4 products;
    hkInt64Vector4Impl::vec2x64_mul_32(absolute.m_quad.xy, xy, products.m_x.m_quad, products.m_y.m_quad);
    hkInt64Vector4Impl::vec2x64_mul_32(absolute.m_quad.zw, zw, products.m_z.m_quad, products.m_w.m_quad);
    products.setFlipSign<3>(products, flip);

    hkSimdInt<128> sum;
    sum.setAdd(products.m_x, products.m_y);
    sum.setAdd(sum, products.m_z);
    return sum;
}

template <>
inline __int64 hkInt64Vector4::getComponent<0>() const {
    return reinterpret_cast<const __int64 *>(&m_quad)[0];
}

template <>
inline __int64 hkInt64Vector4::getComponent<1>() const {
    return reinterpret_cast<const __int64 *>(&m_quad)[1];
}

template <>
inline __int64 hkInt64Vector4::getComponent<2>() const {
    return reinterpret_cast<const __int64 *>(&m_quad)[2];
}

template <>
inline __int64 hkInt64Vector4::getComponent<3>() const {
    return reinterpret_cast<const __int64 *>(&m_quad)[3];
}

inline __int64 hkInt64Vector4::getComponent(int i) const {
    switch (i) {
        case 1:
            return getComponent<1>();
        case 2:
            return getComponent<2>();
        case 3:
            return getComponent<3>();
        default:
            return getComponent<0>();
    }
}

inline void hkInt64Vector4::setComponent(int i, __int64 v) {
    switch (i) {
        case 1:
            setComponent<1>(v);
            break;
        case 2:
            setComponent<2>(v);
            break;
        case 3:
            setComponent<3>(v);
            break;
        default:
            setComponent<0>(v);
            break;
    }
}

template <>
inline __int64 hkInt64Vector4::dot_64<3>(const hkIntVector &a) const {
    const hkVector4fComparison neg = lessZero();
    const hkVector4fComparison negA = a.lessZeroS32();
    hkVector4fComparison notPositive;
    hkVector4fComparison notPositiveA;
    notPositive.setOr(equalZero(), neg);
    notPositiveA.setOr(a.equalZeroS32(), negA);
    hkVector4fComparison flip;
    hkVector4fComparison flipA;
    flip.setAndNot(neg, notPositiveA);
    flipA.setAndNot(negA, notPositive);
    flip.setOr(flip, flipA);

    hkInt64Vector4 absolute;
    absolute.setFlipSign(*this, neg);
    hkIntVector absoluteA;
    absoluteA.setAbsS32(a);
    const __m128i xy = _mm_shuffle_epi32(absoluteA.m_quad, _MM_SHUFFLE(1, 1, 0, 0));
    const __m128i zw = _mm_shuffle_epi32(absoluteA.m_quad, _MM_SHUFFLE(3, 3, 2, 2));
    hkInt64Vector4 products;
    products.m_quad.xy = hkInt64Vector4Impl::vec2x64_mul_32_ret64(absolute.m_quad.xy, xy);
    products.m_quad.zw = hkInt64Vector4Impl::vec2x64_mul_32_ret64(absolute.m_quad.zw, zw);
    products.setFlipSign(products, flip);
    return products.getComponent<2>() + products.getComponent<0>() + products.getComponent<1>();
}

template <int P>
inline void hkInt64Vector4::setPermutation(const hkInt64Vector4 &a) {
    const __m128d xy = _mm_castsi128_pd(a.m_quad.xy);
    const __m128d zw = _mm_castsi128_pd(a.m_quad.zw);
    const __m128d &x = (P & 0x2000) ? zw : xy;
    const __m128d &y = (P & 0x0200) ? zw : xy;
    const __m128d &z = (P & 0x0020) ? zw : xy;
    const __m128d &w = (P & 0x0002) ? zw : xy;
    m_quad.xy = (P & 0xff00) == 0x0100 ? a.m_quad.xy : _mm_castpd_si128(_mm_shuffle_pd(x, y, ((P >> 12) & 1) | ((P >> 7) & 2)));
    m_quad.zw = _mm_castpd_si128(_mm_shuffle_pd(z, w, ((P >> 4) & 1) | ((P << 1) & 2)));
}

template <>
inline void hkInt64Vector4::setPermutation<0x1203>(const hkInt64Vector4 &a) {
    const __m128d xy = _mm_castsi128_pd(a.m_quad.xy);
    const __m128d zw = _mm_castsi128_pd(a.m_quad.zw);
    m_quad.xy = _mm_castpd_si128(_mm_shuffle_pd(xy, zw, 1));
    m_quad.zw = _mm_castpd_si128(_mm_move_sd(zw, xy));
}

template <>
inline void hkInt64Vector4::setPermutation<0x2013>(const hkInt64Vector4 &a) {
    const __m128d xy = _mm_castsi128_pd(a.m_quad.xy);
    const __m128d zw = _mm_castsi128_pd(a.m_quad.zw);
    m_quad.xy = _mm_castpd_si128(_mm_unpacklo_pd(zw, xy));
    m_quad.zw = _mm_castpd_si128(_mm_unpackhi_pd(xy, zw));
}

template <>
inline void hkInt64Vector4::setPermutation<0x3333>(const hkInt64Vector4 &a) {
    const __m128d zw = _mm_castsi128_pd(a.m_quad.zw);
    m_quad.zw = _mm_castpd_si128(_mm_shuffle_pd(zw, zw, 3));
    m_quad.xy = m_quad.zw;
}

template <>
inline void hkInt64Vector4::setUnsignedMul_128<2>(const hkInt64Vector4 &a, const hkInt64Vector4 &b) {
    const __m128i va = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(a.m_quad.zw), _mm_castsi128_pd(a.m_quad.xy)));
    const __m128i vb = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(b.m_quad.zw), _mm_castsi128_pd(b.m_quad.xy)));
    const __m128i highA = _mm_srli_epi64(va, 32);
    const __m128i highB = _mm_srli_epi64(vb, 32);
    const __m128i p00 = _mm_mul_epu32(vb, va);
    const __m128i p11 = _mm_mul_epu32(highB, highA);
    const __m128i p10 = _mm_mul_epu32(highA, vb);
    const __m128i p01 = _mm_mul_epu32(highB, va);

    const __m128i word0 = _mm_srli_epi64(_mm_slli_epi64(p00, 32), 32);
    __m128i word1 = _mm_add_epi64(_mm_srli_epi64(_mm_slli_epi64(p01, 32), 32), _mm_srli_epi64(_mm_slli_epi64(p10, 32), 32));
    __m128i high = _mm_add_epi64(_mm_add_epi64(p11, _mm_srli_epi64(p10, 32)), _mm_srli_epi64(p01, 32));
    word1 = _mm_add_epi64(word1, _mm_srli_epi64(p00, 32));
    high = _mm_add_epi64(high, _mm_srli_epi64(word1, 32));
    const __m128i low = _mm_or_si128(word0, _mm_slli_epi64(word1, 32));
    m_quad.xy = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), _MM_SHUFFLE(3, 2, 3, 2)));
    m_quad.zw = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), _MM_SHUFFLE(1, 0, 1, 0)));
}

template <>
inline __int64 hkInt64Vector4::horizontalMax<3>() const {
    const __m128d zw = _mm_castsi128_pd(m_quad.zw);
    const __m128i zz = _mm_castpd_si128(_mm_shuffle_pd(zw, zw, 0));
    const __m128i max0 = hkInt64Vector4Impl::vec2x64_max(m_quad.xy, zz);
    const __m128i swapped = _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(max0), _mm_castsi128_pd(max0), 1));
    const __m128i max1 = hkInt64Vector4Impl::vec2x64_max(max0, swapped);
    return _mm_cvtsi128_si64(max1);
}

template <>
inline void hkInt64Vector4::zeroComponent<3>() {
    m_quad.zw = _mm_unpacklo_epi64(m_quad.zw, _mm_setzero_si128());
}

// The first component of a pair is the higher half.
inline void hkInt64Vector4::loadXy(const hkSimdInt<128> &v) {
    const __m128d quad = _mm_castsi128_pd(v.m_quad);
    m_quad.xy = _mm_castpd_si128(_mm_shuffle_pd(quad, quad, 1));
}

inline void hkInt64Vector4::loadZw(const hkSimdInt<128> &v) {
    const __m128d quad = _mm_castsi128_pd(v.m_quad);
    m_quad.zw = _mm_castpd_si128(_mm_shuffle_pd(quad, quad, 1));
}

inline void hkInt64Vector4::storeXy(hkSimdInt<128> &v) const {
    const __m128d quad = _mm_castsi128_pd(m_quad.xy);
    v.m_quad = _mm_castpd_si128(_mm_shuffle_pd(quad, quad, 1));
}

inline void hkInt64Vector4::storeZw(hkSimdInt<128> &v) const {
    const __m128d quad = _mm_castsi128_pd(m_quad.zw);
    v.m_quad = _mm_castpd_si128(_mm_shuffle_pd(quad, quad, 1));
}

inline void hkInt64Vector4::setUnsignedDiv(const hkInt64Vector4 &a, const hkInt64Vector4 &b) {
    const unsigned __int64 x = static_cast<unsigned __int64>(a.getComponent<0>()) / static_cast<unsigned __int64>(b.getComponent<0>());
    const unsigned __int64 y = static_cast<unsigned __int64>(a.getComponent<1>()) / static_cast<unsigned __int64>(b.getComponent<1>());
    const unsigned __int64 z = static_cast<unsigned __int64>(a.getComponent<2>()) / static_cast<unsigned __int64>(b.getComponent<2>());
    const unsigned __int64 w = static_cast<unsigned __int64>(a.getComponent<3>()) / static_cast<unsigned __int64>(b.getComponent<3>());
    set(x, y, z, w);
}

inline void hkInt64Vector4::convertS64ToF64(hkVector4d &out) const {
    out.set(static_cast<double>(getComponent<0>()), static_cast<double>(getComponent<1>()), static_cast<double>(getComponent<2>()),
            static_cast<double>(getComponent<3>()));
}

template <int N, hkMathIoMode A>
inline void hkInt64Vector4::load(const unsigned __int64 *p) {
    m_quad.xy = _mm_load_si128(reinterpret_cast<const __m128i *>(p));
    m_quad.zw = _mm_load_si128(reinterpret_cast<const __m128i *>(p + 2));
}

template <int N, hkMathIoMode A>
inline void hkInt64Vector4::store(unsigned __int64 *p) const {
    _mm_store_si128(reinterpret_cast<__m128i *>(p), m_quad.xy);
    _mm_store_si128(reinterpret_cast<__m128i *>(p + 2), m_quad.zw);
}
