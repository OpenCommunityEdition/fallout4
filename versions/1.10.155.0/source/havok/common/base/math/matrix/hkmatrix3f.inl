#pragma once

inline hkVector4f &hkMatrix3f::getColumn(int x) {
    return (&m_col0)[x];
}

inline const hkVector4f &hkMatrix3f::getColumn(int x) const {
    return (&m_col0)[x];
}

template <int I>
inline const hkVector4f &hkMatrix3f::getColumn() const {
    return (&m_col0)[I];
}

template <int I>
inline hkVector4f &hkMatrix3f::getColumn() {
    return (&m_col0)[I];
}

template <int I>
inline void hkMatrix3f::setColumn(const hkVector4f &c) {
    (&m_col0)[I] = c;
}

inline float &hkMatrix3f::operator()(int row, int col) {
    return getColumn(col)(row);
}

inline const float &hkMatrix3f::operator()(int row, int col) const {
    return getColumn(col)(row);
}

template <int ROW, int COL>
inline const hkSimdFloat32 hkMatrix3f::getElement() const {
    return getColumn<COL>().template getComponent<ROW>();
}

template <int ROW, int COL>
inline void hkMatrix3f::setElement(const hkSimdFloat32 &s) {
    getColumn<COL>().template setComponent<ROW>(s);
}

inline void hkMatrix3f::operator=(const hkMatrix3f &m) {
    m_col0 = m.m_col0;
    m_col1 = m.m_col1;
    m_col2 = m.m_col2;
}

inline void hkMatrix3f::setCols(const hkVector4f &c0, const hkVector4f &c1, const hkVector4f &c2) {
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

inline void hkVector4f::_setRotatedDir(const hkMatrix3f &r, const hkVector4f &b) {
    const __m128 x = _mm_mul_ps(r.getColumn<0>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0));
    const __m128 y = _mm_mul_ps(r.getColumn<1>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55));
    const __m128 z = _mm_mul_ps(r.getColumn<2>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa));
    m_quad = _mm_add_ps(_mm_add_ps(x, y), z);
}

inline void hkVector4f::_setRotatedInverseDir(const hkMatrix3f &r, const hkVector4f &b) {
    const __m128 lo = _mm_unpacklo_ps(r.getColumn<0>().m_quad, r.getColumn<1>().m_quad);
    const __m128 hi = _mm_unpackhi_ps(r.getColumn<0>().m_quad, r.getColumn<1>().m_quad);
    const __m128 row0 = _mm_shuffle_ps(lo, r.getColumn<2>().m_quad, _MM_SHUFFLE(3, 0, 1, 0));
    const __m128 row1 = _mm_shuffle_ps(lo, r.getColumn<2>().m_quad, _MM_SHUFFLE(3, 1, 3, 2));
    const __m128 row2 = _mm_shuffle_ps(hi, r.getColumn<2>().m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    const __m128 x = _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0), row0);
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0x55), row1);
    const __m128 z = _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa), row2);
    m_quad = _mm_add_ps(_mm_add_ps(x, y), z);
}

inline void hkVector4f::setMul3(const hkMatrix3f &a, const hkVector4f &b) {
    _setRotatedDir(a, b);
}
