#pragma once

inline hkVector4f &hkTransformf::getColumn(int x) {
    return reinterpret_cast<hkVector4f *>(this)[x];
}

inline const hkVector4f &hkTransformf::getColumn(int x) const {
    return reinterpret_cast<const hkVector4f *>(this)[x];
}

template <int I>
inline const hkVector4f &hkTransformf::getColumn() const {
    return reinterpret_cast<const hkVector4f *>(this)[I];
}

template <int I>
inline void hkTransformf::setColumn(const hkVector4f &c) {
    reinterpret_cast<hkVector4f *>(this)[I] = c;
}

inline void hkTransformf::setTranslation(const hkVector4f &v) {
    m_translation = v;
}

inline hkRotationf &hkTransformf::getRotation() {
    return m_rotation;
}

inline const hkRotationf &hkTransformf::getRotation() const {
    return m_rotation;
}

inline hkVector4f &hkTransformf::getTranslation() {
    return m_translation;
}

inline const hkVector4f &hkTransformf::getTranslation() const {
    return m_translation;
}

inline void hkVector4f::_setTransformedPos(const hkTransformf &t, const hkVector4f &b) {
    const __m128 x = _mm_mul_ps(t.getColumn<0>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0));
    const __m128 y = _mm_mul_ps(t.getColumn<1>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55));
    const __m128 z = _mm_mul_ps(t.getColumn<2>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa));
    m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(x, y), z), t.getColumn<3>().m_quad);
}

inline void hkVector4f::_setTransformedInversePos(const hkTransformf &t, const hkVector4f &b) {
    hkVector4f d;
    d.setSub(b, t.getColumn<3>());
    _setRotatedInverseDir(t.getRotation(), d);
}
