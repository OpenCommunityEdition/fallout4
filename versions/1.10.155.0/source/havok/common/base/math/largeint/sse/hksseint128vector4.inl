#pragma once

inline const hkVector4fComparison hkInt128Vector4::lessZero() const {
    const __m128i yx = _mm_unpackhi_epi32(m_y.m_quad, m_x.m_quad);
    const __m128i wz = _mm_unpackhi_epi32(m_w.m_quad, m_z.m_quad);
    const __m128 signs = _mm_shuffle_ps(_mm_castsi128_ps(yx), _mm_castsi128_ps(wz), _MM_SHUFFLE(2, 3, 2, 3));
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(signs), 31)));
}

template <>
inline void hkInt128Vector4::setFlipSign<3>(const hkInt128Vector4 &a, const hkVector4fComparison &mask) {
    const __m128 quad = mask.m_mask;
    m_x.setFlipSign(a.m_x, hkVector4fComparison::convert(_mm_shuffle_ps(quad, quad, _MM_SHUFFLE(0, 0, 0, 0))));
    m_y.setFlipSign(a.m_y, hkVector4fComparison::convert(_mm_shuffle_ps(quad, quad, _MM_SHUFFLE(1, 1, 1, 1))));
    m_z.setFlipSign(a.m_z, hkVector4fComparison::convert(_mm_shuffle_ps(quad, quad, _MM_SHUFFLE(2, 2, 2, 2))));
}
