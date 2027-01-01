#pragma once
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

// The masks of two components.
static const __declspec(align(16)) unsigned __int64 hkVector4Comparison_maskTable_d[4 * 2] = {
    0, 0, ~0ULL, 0, 0, ~0ULL, ~0ULL, ~0ULL,
};

__forceinline int calcMask(int xy, int zw) {
    return xy | (zw << 2);
}

__forceinline hkVector4ComparisonMask::Mask hkVector4dComparison::getMaskForComponent(int i) {
    return static_cast<hkVector4ComparisonMask::Mask>(1 << i);
}

__forceinline const hkVector4dComparison hkVector4dComparison::convert(const hkQuadDouble64 &x) {
    hkVector4dComparison r;
    r.m_mask = x;
    return r;
}

__forceinline void hkVector4dComparison::setAnd(const hkVector4dComparison &a, const hkVector4dComparison &b) {
    m_mask.xy = _mm_and_pd(a.m_mask.xy, b.m_mask.xy);
    m_mask.zw = _mm_and_pd(a.m_mask.zw, b.m_mask.zw);
}

__forceinline void hkVector4dComparison::setAndNot(const hkVector4dComparison &a, const hkVector4dComparison &b) {
    m_mask.xy = _mm_andnot_pd(b.m_mask.xy, a.m_mask.xy);
    m_mask.zw = _mm_andnot_pd(b.m_mask.zw, a.m_mask.zw);
}

__forceinline void hkVector4dComparison::setXor(const hkVector4dComparison &a, const hkVector4dComparison &b) {
    m_mask.xy = _mm_xor_pd(a.m_mask.xy, b.m_mask.xy);
    m_mask.zw = _mm_xor_pd(a.m_mask.zw, b.m_mask.zw);
}

__forceinline void hkVector4dComparison::setNot(const hkVector4dComparison &a) {
    const __m128i zero = _mm_setzero_si128();
    m_mask.xy = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_castpd_si128(a.m_mask.xy), zero));
    m_mask.zw = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_castpd_si128(a.m_mask.zw), zero));
}

__forceinline void hkVector4dComparison::setOr(const hkVector4dComparison &a, const hkVector4dComparison &b) {
    m_mask.xy = _mm_or_pd(a.m_mask.xy, b.m_mask.xy);
    m_mask.zw = _mm_or_pd(a.m_mask.zw, b.m_mask.zw);
}

__forceinline void hkVector4dComparison::setSelect(const hkVector4dComparison &comp, const hkVector4dComparison &trueValue, const hkVector4dComparison &falseValue) {
    m_mask.xy = _mm_or_pd(_mm_and_pd(comp.m_mask.xy, trueValue.m_mask.xy), _mm_andnot_pd(comp.m_mask.xy, falseValue.m_mask.xy));
    m_mask.zw = _mm_or_pd(_mm_and_pd(comp.m_mask.zw, trueValue.m_mask.zw), _mm_andnot_pd(comp.m_mask.zw, falseValue.m_mask.zw));
}

template <int M>
__forceinline void hkVector4dComparison::setSelect(const hkVector4dComparison &trueValue, const hkVector4dComparison &falseValue) {
    hkVector4dComparison comp;
    comp.set<M>();
    setSelect(comp, trueValue, falseValue);
}

__forceinline void hkVector4dComparison::set(hkVector4ComparisonMask::Mask m) {
    m_mask.xy = *reinterpret_cast<const __m128d *>(&hkVector4Comparison_maskTable_d[(m & 3) << 1]);
    m_mask.zw = *reinterpret_cast<const __m128d *>(&hkVector4Comparison_maskTable_d[(m >> 2) << 1]);
}

template <int M>
__forceinline __m128d hkVector4Comparison_halfMask() {
    return *reinterpret_cast<const __m128d *>(&hkVector4Comparison_maskTable_d[M * 2]);
}

template <>
__forceinline __m128d hkVector4Comparison_halfMask<0>() {
    return _mm_setzero_pd();
}

template <>
__forceinline __m128d hkVector4Comparison_halfMask<3>() {
    const __m128i zero = _mm_setzero_si128();
    return _mm_castsi128_pd(_mm_cmpeq_epi32(zero, zero));
}

template <int M>
__forceinline void hkVector4dComparison::set() {
    m_mask.xy = hkVector4Comparison_halfMask<(M & 3)>();
    m_mask.zw = hkVector4Comparison_halfMask<(M >> 2)>();
}

__forceinline unsigned int hkVector4dComparison::allAreSet(hkVector4ComparisonMask::Mask m) const {
    return (calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)) & m) == m;
}

template <int M>
__forceinline unsigned int hkVector4dComparison::allAreSet() const {
    return (calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)) & M) == M;
}

__forceinline unsigned int hkVector4dComparison::allAreSet() const {
    return calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)) == hkVector4ComparisonMask::MASK_XYZW;
}

__forceinline unsigned int hkVector4dComparison::anyIsSet(hkVector4ComparisonMask::Mask m) const {
    return calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)) & m;
}

template <int M>
__forceinline unsigned int hkVector4dComparison::anyIsSet() const {
    return calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)) & M;
}

__forceinline unsigned int hkVector4dComparison::anyIsSet() const {
    return _mm_movemask_pd(m_mask.xy) | _mm_movemask_pd(m_mask.zw);
}

__forceinline hkVector4ComparisonMask::Mask hkVector4dComparison::getMask() const {
    return static_cast<hkVector4ComparisonMask::Mask>(calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)));
}

__forceinline hkVector4ComparisonMask::Mask hkVector4dComparison::getMask(hkVector4ComparisonMask::Mask m) const {
    return static_cast<hkVector4ComparisonMask::Mask>(calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)) & m);
}

template <int M>
__forceinline hkVector4ComparisonMask::Mask hkVector4dComparison::getMask() const {
    return static_cast<hkVector4ComparisonMask::Mask>(calcMask(_mm_movemask_pd(m_mask.xy), _mm_movemask_pd(m_mask.zw)) & M);
}

__forceinline int hkVector4dComparison::getIndexOfFirstComponentSet() const {
    return hkVector4Comparison_maskToFirstIndex[getMask()];
}

__forceinline int hkVector4dComparison::getIndexOfLastComponentSet() const {
    return hkVector4Comparison_maskToLastIndex[getMask()];
}

template <>
__forceinline const hkVector4dComparison hkVector4dComparison::horizontalAnd<3>() const {
    const __m128d xz = _mm_and_pd(m_mask.zw, m_mask.xy);
    hkVector4dComparison r;
    r.m_mask.xy = _mm_and_pd(_mm_unpackhi_pd(m_mask.xy, m_mask.xy), _mm_unpacklo_pd(xz, xz));
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

template <>
__forceinline const hkVector4dComparison hkVector4dComparison::horizontalAnd<4>() const {
    const __m128d pairs = _mm_and_pd(m_mask.zw, m_mask.xy);
    hkVector4dComparison r;
    r.m_mask.xy = _mm_and_pd(_mm_shuffle_pd(pairs, pairs, 1), pairs);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

template <>
__forceinline const hkVector4dComparison hkVector4dComparison::horizontalOr<3>() const {
    const __m128d xz = _mm_or_pd(m_mask.zw, m_mask.xy);
    hkVector4dComparison r;
    r.m_mask.xy = _mm_or_pd(_mm_unpackhi_pd(m_mask.xy, m_mask.xy), _mm_unpacklo_pd(xz, xz));
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

template <>
__forceinline const hkVector4dComparison hkVector4dComparison::horizontalOr<4>() const {
    const __m128d pairs = _mm_or_pd(m_mask.zw, m_mask.xy);
    hkVector4dComparison r;
    r.m_mask.xy = _mm_or_pd(_mm_shuffle_pd(pairs, pairs, 1), pairs);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}
