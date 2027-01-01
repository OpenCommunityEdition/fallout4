#pragma once

#define HK_MASK_ROW(M) ((M) & 1 ? ~0u : 0u), ((M) & 2 ? ~0u : 0u), ((M) & 4 ? ~0u : 0u), ((M) & 8 ? ~0u : 0u)
static const __declspec(align(16)) unsigned int hkVector4Comparison_maskTable[16 * 4] = {
    HK_MASK_ROW(0),  HK_MASK_ROW(1),  HK_MASK_ROW(2),  HK_MASK_ROW(3),  HK_MASK_ROW(4),  HK_MASK_ROW(5),  HK_MASK_ROW(6),  HK_MASK_ROW(7),
    HK_MASK_ROW(8),  HK_MASK_ROW(9),  HK_MASK_ROW(10), HK_MASK_ROW(11), HK_MASK_ROW(12), HK_MASK_ROW(13), HK_MASK_ROW(14), HK_MASK_ROW(15),
};
#undef HK_MASK_ROW

// The index of the lowest and of the highest bit of a mask.
extern const unsigned char hkVector4Comparison_maskToFirstIndex[16];
extern const unsigned char hkVector4Comparison_maskToLastIndex[16];

__forceinline hkVector4ComparisonMask::Mask hkVector4fComparison::getMaskForComponent(int i) {
    return static_cast<hkVector4ComparisonMask::Mask>(1 << i);
}

__forceinline void hkVector4fComparison::set(hkVector4ComparisonMask::Mask m) {
    m_mask = _mm_load_ps(reinterpret_cast<const float *>(&hkVector4Comparison_maskTable[m << 2]));
}

template <int M>
__forceinline void hkVector4fComparison::set() {
    m_mask = _mm_load_ps(reinterpret_cast<const float *>(&hkVector4Comparison_maskTable[M * 4]));
}

template <>
__forceinline void hkVector4fComparison::set<0>() {
    m_mask = _mm_setzero_ps();
}

template <>
__forceinline void hkVector4fComparison::set<15>() {
    const __m128i zero = _mm_setzero_si128();
    m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(zero, zero));
}

template <int M>
__forceinline void hkVector4fComparison::setSelect(const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    hkVector4fComparison comp;
    comp.set<M>();
    setSelect(comp, trueValue, falseValue);
}

template <>
__forceinline void hkVector4fComparison::setSelect<1>(const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    m_mask = _mm_move_ss(falseValue.m_mask, trueValue.m_mask);
}

template <>
__forceinline void hkVector4fComparison::setSelect<3>(const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    m_mask = _mm_shuffle_ps(trueValue.m_mask, falseValue.m_mask, _MM_SHUFFLE(3, 2, 1, 0));
}

__forceinline const hkVector4fComparison hkVector4fComparison::convert(const __m128 &x) {
    hkVector4fComparison r;
    r.m_mask = x;
    return r;
}

__forceinline void hkVector4fComparison::setAnd(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_and_ps(a.m_mask, b.m_mask);
}

__forceinline void hkVector4fComparison::setAndNot(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_andnot_ps(b.m_mask, a.m_mask);
}

__forceinline void hkVector4fComparison::setXor(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_xor_ps(a.m_mask, b.m_mask);
}

__forceinline void hkVector4fComparison::setNot(const hkVector4fComparison &a) {
    m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(a.m_mask), _mm_setzero_si128()));
}

__forceinline void hkVector4fComparison::setOr(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_or_ps(a.m_mask, b.m_mask);
}

__forceinline void hkVector4fComparison::setSelect(const hkVector4fComparison &comp, const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    m_mask = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_mask), _mm_andnot_ps(comp.m_mask, falseValue.m_mask));
}

__forceinline unsigned int hkVector4fComparison::allAreSet(hkVector4ComparisonMask::Mask m) const {
    return (_mm_movemask_ps(m_mask) & m) == m;
}

template <int M>
__forceinline unsigned int hkVector4fComparison::allAreSet() const {
    return M == hkVector4ComparisonMask::MASK_XYZW ? _mm_movemask_ps(m_mask) == M : (_mm_movemask_ps(m_mask) & M) == M;
}

__forceinline unsigned int hkVector4fComparison::allAreSet() const {
    return _mm_movemask_ps(m_mask) == hkVector4ComparisonMask::MASK_XYZW;
}

__forceinline unsigned int hkVector4fComparison::anyIsSet(hkVector4ComparisonMask::Mask m) const {
    return _mm_movemask_ps(m_mask) & m;
}

template <int M>
__forceinline unsigned int hkVector4fComparison::anyIsSet() const {
    return M == hkVector4ComparisonMask::MASK_XYZW ? _mm_movemask_ps(m_mask) : _mm_movemask_ps(m_mask) & M;
}

__forceinline unsigned int hkVector4fComparison::anyIsSet() const {
    return _mm_movemask_ps(m_mask);
}

__forceinline hkVector4ComparisonMask::Mask hkVector4fComparison::getMask() const {
    return static_cast<hkVector4ComparisonMask::Mask>(_mm_movemask_ps(m_mask));
}

__forceinline hkVector4ComparisonMask::Mask hkVector4fComparison::getMask(hkVector4ComparisonMask::Mask m) const {
    return static_cast<hkVector4ComparisonMask::Mask>(_mm_movemask_ps(m_mask) & m);
}

template <int M>
__forceinline hkVector4ComparisonMask::Mask hkVector4fComparison::getMask() const {
    return static_cast<hkVector4ComparisonMask::Mask>(_mm_movemask_ps(m_mask) & M);
}

__forceinline int hkVector4fComparison::getIndexOfFirstComponentSet() const {
    return hkVector4Comparison_maskToFirstIndex[_mm_movemask_ps(m_mask)];
}

__forceinline int hkVector4fComparison::getIndexOfLastComponentSet() const {
    return hkVector4Comparison_maskToLastIndex[_mm_movemask_ps(m_mask)];
}

template <>
__forceinline const hkVector4fComparison hkVector4fComparison::horizontalAnd<3>() const {
    const __m128 xy = _mm_and_ps(_mm_shuffle_ps(m_mask, m_mask, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(m_mask, m_mask, _MM_SHUFFLE(0, 0, 0, 0)));
    return convert(_mm_and_ps(xy, _mm_shuffle_ps(m_mask, m_mask, _MM_SHUFFLE(2, 2, 2, 2))));
}

template <>
__forceinline const hkVector4fComparison hkVector4fComparison::horizontalAnd<4>() const {
    const __m128 pairs = _mm_and_ps(_mm_shuffle_ps(m_mask, m_mask, _MM_SHUFFLE(1, 0, 3, 2)), m_mask);
    return convert(_mm_and_ps(_mm_shuffle_ps(pairs, pairs, _MM_SHUFFLE(2, 3, 0, 1)), pairs));
}
