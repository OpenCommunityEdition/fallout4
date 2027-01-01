#pragma once

extern const __declspec(align(16)) unsigned int hkVector4Comparison_maskTable[16 * 4];

inline hkVector4ComparisonMask::Mask hkVector4fComparison::getMaskForComponent(int i) {
    return static_cast<hkVector4ComparisonMask::Mask>(1 << i);
}

inline void hkVector4fComparison::set(hkVector4ComparisonMask::Mask m) {
    m_mask = *reinterpret_cast<const __m128 *>(&hkVector4Comparison_maskTable[m * 4]);
}

template <int M>
inline void hkVector4fComparison::set() {
    m_mask = *reinterpret_cast<const __m128 *>(&hkVector4Comparison_maskTable[M * 4]);
}

template <>
inline void hkVector4fComparison::set<0>() {
    m_mask = _mm_setzero_ps();
}

template <int M>
inline void hkVector4fComparison::setSelect(const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    hkVector4fComparison comp;
    comp.set<M>();
    setSelect(comp, trueValue, falseValue);
}

template <>
inline void hkVector4fComparison::setSelect<1>(const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    m_mask = _mm_move_ss(falseValue.m_mask, trueValue.m_mask);
}

template <>
inline void hkVector4fComparison::setSelect<3>(const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    m_mask = _mm_shuffle_ps(trueValue.m_mask, falseValue.m_mask, _MM_SHUFFLE(3, 2, 1, 0));
}

inline const hkVector4fComparison hkVector4fComparison::convert(const __m128 &x) {
    hkVector4fComparison r;
    r.m_mask = x;
    return r;
}

inline void hkVector4fComparison::setAnd(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_and_ps(a.m_mask, b.m_mask);
}

inline void hkVector4fComparison::setAndNot(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_andnot_ps(b.m_mask, a.m_mask);
}

inline void hkVector4fComparison::setXor(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_xor_ps(a.m_mask, b.m_mask);
}

inline void hkVector4fComparison::setNot(const hkVector4fComparison &a) {
    m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(a.m_mask), _mm_setzero_si128()));
}

inline void hkVector4fComparison::setOr(const hkVector4fComparison &a, const hkVector4fComparison &b) {
    m_mask = _mm_or_ps(a.m_mask, b.m_mask);
}

inline void hkVector4fComparison::setSelect(const hkVector4fComparison &comp, const hkVector4fComparison &trueValue, const hkVector4fComparison &falseValue) {
    m_mask = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_mask), _mm_andnot_ps(comp.m_mask, falseValue.m_mask));
}

inline unsigned int hkVector4fComparison::allAreSet(hkVector4ComparisonMask::Mask m) const {
    return (_mm_movemask_ps(m_mask) & m) == m;
}

template <int M>
inline unsigned int hkVector4fComparison::allAreSet() const {
    return M == hkVector4ComparisonMask::MASK_XYZW ? _mm_movemask_ps(m_mask) == M : (_mm_movemask_ps(m_mask) & M) == M;
}

inline unsigned int hkVector4fComparison::allAreSet() const {
    return _mm_movemask_ps(m_mask) == hkVector4ComparisonMask::MASK_XYZW;
}

inline unsigned int hkVector4fComparison::anyIsSet(hkVector4ComparisonMask::Mask m) const {
    return _mm_movemask_ps(m_mask) & m;
}

template <int M>
inline unsigned int hkVector4fComparison::anyIsSet() const {
    return M == hkVector4ComparisonMask::MASK_XYZW ? _mm_movemask_ps(m_mask) : _mm_movemask_ps(m_mask) & M;
}

inline unsigned int hkVector4fComparison::anyIsSet() const {
    return _mm_movemask_ps(m_mask);
}

inline hkVector4ComparisonMask::Mask hkVector4fComparison::getMask() const {
    return static_cast<hkVector4ComparisonMask::Mask>(_mm_movemask_ps(m_mask));
}

inline hkVector4ComparisonMask::Mask hkVector4fComparison::getMask(hkVector4ComparisonMask::Mask m) const {
    return static_cast<hkVector4ComparisonMask::Mask>(_mm_movemask_ps(m_mask) & m);
}

template <int M>
inline hkVector4ComparisonMask::Mask hkVector4fComparison::getMask() const {
    return static_cast<hkVector4ComparisonMask::Mask>(_mm_movemask_ps(m_mask) & M);
}
