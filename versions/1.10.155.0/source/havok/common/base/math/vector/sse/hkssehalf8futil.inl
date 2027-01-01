#pragma once
#include <emmintrin.h>

namespace hkHalf8Util {

template <hkMathRoundingMode R, hkMathIoMode A>
__forceinline void pack(const hkVector4f &v0, const hkVector4f &v1, hkHalf *__restrict packedHalf8) {
    const __m128i tmp0 = _mm_srai_epi32(_mm_castps_si128(v0.m_quad), 16);
    const __m128i tmp1 = _mm_srai_epi32(_mm_castps_si128(v1.m_quad), 16);
    const __m128i result = _mm_packs_epi32(tmp0, tmp1);
    _mm_store_si128(reinterpret_cast<__m128i *>(packedHalf8), result);
}

__forceinline void unpackFirst(const hkHalf *packedHalf8, hkVector4f &v0) {
    v0.m_quad = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), *reinterpret_cast<const __m128i *>(packedHalf8)));
}

__forceinline void unpackSecond(const hkHalf *packedHalf8, hkVector4f &v1) {
    v1.m_quad = _mm_castsi128_ps(_mm_unpackhi_epi16(_mm_setzero_si128(), *reinterpret_cast<const __m128i *>(packedHalf8)));
}

template <hkMathIoMode A>
__forceinline void unpack(const hkHalf *__restrict packedHalf8, hkVector4f *__restrict v0, hkVector4f *__restrict v1) {
    const __m128i zero = _mm_setzero_si128();
    const __m128i packed = *reinterpret_cast<const __m128i *>(packedHalf8);
    v0->m_quad = _mm_castsi128_ps(_mm_unpacklo_epi16(zero, packed));
    v1->m_quad = _mm_castsi128_ps(_mm_unpackhi_epi16(zero, packed));
}

template <hkMathRoundingMode R>
__forceinline void packInterleaved(const hkVector4f &v0, const hkVector4f &v1, hkVector4f &packedHalf8) {
    const __m128 tmp0 = _mm_mul_ps(v0.m_quad, g_vectorfConstants[HK_QUADREAL_PACK_HALF]);
    const __m128 tmp1 = _mm_mul_ps(v1.m_quad, g_vectorfConstants[HK_QUADREAL_PACK_HALF]);
    const __m128i low = _mm_srli_epi32(_mm_castps_si128(tmp1), 16);
    const __m128i high = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(tmp0), 16), 16);
    packedHalf8.m_quad = _mm_or_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low));
}

__forceinline void unpackFirstInterleaved(const hkVector4f &packedHalf8, hkVector4f &v0) {
    v0.m_quad = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(packedHalf8.m_quad), 16), 16));
}

__forceinline void unpackSecondInterleaved(const hkVector4f &packedHalf8, hkVector4f &v1) {
    v1.m_quad = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(packedHalf8.m_quad), 16));
}

__forceinline void unpackInterleaved(const hkVector4f &packedHalf8, hkVector4f &v0, hkVector4f &v1) {
    unpackFirstInterleaved(packedHalf8, v0);
    unpackSecondInterleaved(packedHalf8, v1);
}

}  // namespace hkHalf8Util
