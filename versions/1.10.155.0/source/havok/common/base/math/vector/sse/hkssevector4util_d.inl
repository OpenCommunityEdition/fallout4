#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"

template <>
__forceinline void hkVector4UtilImpl<double>::sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &sinOut, hkSimdDouble64 &cosOut) {
    hkMath::twoSinCos(r.m_real, sinOut.m_real, cosOut.m_real);
}

template <>
__forceinline void hkVector4UtilImpl<double>::sinCosApproximation(const hkSimdDouble64 &r, hkSimdDouble64 &sinOut, hkSimdDouble64 &cosOut) {
    const __m128d sc = hkMath::twoSinCosApproximation(r.m_real);
    sinOut.m_real = _mm_shuffle_pd(sc, sc, 0);
    cosOut.m_real = _mm_shuffle_pd(sc, sc, 3);
}

template <>
__forceinline hkSimdDouble64 hkVector4UtilImpl<double>::aCos(const hkSimdDouble64 &r) {
    return hkSimdDouble64::convert(hkMath::twoAcos(r.m_real));
}

template <>
__forceinline void hkVector4UtilImpl<double>::convertQuaternionToRotation(const hkQuaterniond &qi, hkRotationd &rOut) {
    static const __declspec(align(16)) unsigned __int64 negateMaskX[2] = {0x8000000000000000ULL, 0};
    static const __declspec(align(16)) unsigned __int64 negateMaskY[2] = {0, 0x8000000000000000ULL};
    static const __declspec(align(16)) unsigned __int64 negateMaskXY[2] = {0x8000000000000000ULL, 0x8000000000000000ULL};

    const __m128d xy = qi.m_vec.m_quad.xy;
    const __m128d zw = qi.m_vec.m_quad.zw;
    const __m128d xy2 = _mm_add_pd(xy, xy);
    const __m128d zw2 = _mm_add_pd(zw, zw);
    const __m128d zz2 = _mm_unpacklo_pd(zw2, zw2);
    const __m128d xx = _mm_mul_sd(xy, xy2);
    const __m128d yyxy = _mm_mul_pd(_mm_shuffle_pd(xy, xy, 1), _mm_unpackhi_pd(xy2, xy2));
    const __m128d xzyz = _mm_mul_pd(zz2, xy);
    __m128d zzwz = _mm_xor_pd(_mm_mul_pd(zz2, zw), *reinterpret_cast<const __m128d *>(negateMaskX));
    __m128d wywx = _mm_mul_pd(_mm_shuffle_pd(xy2, xy2, 1), _mm_unpackhi_pd(zw, zw));
    zzwz = _mm_add_sd(zzwz, g_vectordConstants[HK_QUADREAL_1000].xy);
    const __m128d zDiagonal = _mm_sub_sd(_mm_sub_sd(g_vectordConstants[HK_QUADREAL_1000].xy, xx), yyxy);
    __m128d tmp0 = _mm_xor_pd(*reinterpret_cast<const __m128d *>(negateMaskY), yyxy);
    const __m128d tmp1 = _mm_xor_pd(*reinterpret_cast<const __m128d *>(negateMaskXY), xzyz);
    wywx = _mm_xor_pd(wywx, *reinterpret_cast<const __m128d *>(negateMaskXY));

    hkVector4d c0;
    c0.m_quad.xy = _mm_sub_pd(zzwz, tmp0);
    c0.m_quad.zw = _mm_sub_pd(wywx, tmp1);
    rOut.setColumn<0>(c0);
    tmp0 = _mm_move_sd(tmp0, xx);
    zzwz = _mm_sub_pd(_mm_xor_pd(zzwz, *reinterpret_cast<const __m128d *>(negateMaskY)), tmp0);
    wywx = _mm_sub_pd(_mm_xor_pd(wywx, *reinterpret_cast<const __m128d *>(negateMaskXY)), tmp1);
    hkVector4d c1;
    c1.m_quad.xy = _mm_shuffle_pd(zzwz, zzwz, 1);
    c1.m_quad.zw = _mm_shuffle_pd(wywx, wywx, 1);
    rOut.setColumn<1>(c1);
    hkVector4d c2;
    c2.m_quad.xy = _mm_unpackhi_pd(c1.m_quad.zw, c0.m_quad.zw);
    c2.m_quad.zw = zDiagonal;
    rOut.setColumn<2>(c2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::convertVector(const hkVector4d &v, hkVector4f &result) {
    result.m_quad = _mm_movelh_ps(_mm_cvtpd_ps(v.m_quad.xy), _mm_cvtpd_ps(v.m_quad.zw));
}

template <>
__forceinline void hkVector4UtilImpl<double>::convertVector(const hkVector4d &v, hkVector4d &result) {
    result = v;
}
