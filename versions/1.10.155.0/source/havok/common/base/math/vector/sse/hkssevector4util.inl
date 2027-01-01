#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"

template <>
__forceinline hkSimdFloat32 hkVector4UtilImpl<float>::atan2(const hkSimdFloat32 &y, const hkSimdFloat32 &x) {
    return hkSimdFloat32::convert(hkMath::quadAtan2(y.m_real, x.m_real));
}

template <>
__forceinline void hkVector4UtilImpl<float>::atan2(const hkVector4f &y, const hkVector4f &x, hkVector4f &result) {
    result.m_quad = hkMath::quadAtan2(y.m_quad, x.m_quad);
}

template <>
__forceinline hkSimdFloat32 hkVector4UtilImpl<float>::atan2(const hkVector4f &v) {
    return atan2(v.getComponent<1>(), v.getComponent<0>());
}

template <>
__forceinline void hkVector4UtilImpl<float>::sinCos(const hkSimdFloat32 &r, hkSimdFloat32 &sinOut, hkSimdFloat32 &cosOut) {
    hkMath::quadSinCos(r.m_real, sinOut.m_real, cosOut.m_real);
}

template <>
__forceinline void hkVector4UtilImpl<float>::sinCosApproximation(const hkSimdFloat32 &r, hkSimdFloat32 &sinOut, hkSimdFloat32 &cosOut) {
    const __m128 sc = hkMath::quadSinCosApproximation(r.m_real);
    sinOut.m_real = _mm_shuffle_ps(sc, sc, 0);
    cosOut.m_real = _mm_shuffle_ps(sc, sc, _MM_SHUFFLE(1, 1, 1, 1));
}

template <>
__forceinline void hkVector4UtilImpl<float>::aSin(const hkVector4f &v, hkVector4f &result) {
    result.m_quad = hkMath::quadAsin(v.m_quad);
}

template <>
__forceinline hkSimdFloat32 hkVector4UtilImpl<float>::aSin(const hkSimdFloat32 &r) {
    return hkSimdFloat32::convert(hkMath::quadAsin(r.m_real));
}

template <>
__forceinline void hkVector4UtilImpl<float>::aCos(const hkVector4f &v, hkVector4f &result) {
    result.m_quad = hkMath::quadAcos(v.m_quad);
}

template <>
__forceinline hkSimdFloat32 hkVector4UtilImpl<float>::aCos(const hkSimdFloat32 &r) {
    return hkSimdFloat32::convert(hkMath::quadAcos(r.m_real));
}

template <>
__forceinline void hkVector4UtilImpl<float>::convertQuaternionToRotation(const hkQuaternionf &qi, hkRotationf &rOut) {
    static const __declspec(align(16)) unsigned int negateMask0[4] = {0, 0x80000000, 0x80000000, 0x80000000};
    static const __declspec(align(16)) unsigned int negateMask1[4] = {0x80000000, 0, 0x80000000, 0x80000000};

    const __m128 xyzw = qi.m_vec.m_quad;
    const __m128 xyzw2 = _mm_add_ps(xyzw, xyzw);
    const __m128 yyzz = _mm_mul_ps(_mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2, 2, 1, 1)), _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1, 0, 0, 1)));
    const __m128 zwww = _mm_mul_ps(_mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3, 3, 3, 2)), _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0, 1, 2, 2)));
    const __m128 xx = _mm_mul_ss(xyzw, xyzw2);

    __m128 tmp1 = _mm_xor_ps(*reinterpret_cast<const __m128 *>(negateMask0), yyzz);
    __m128 tmp2 = _mm_xor_ps(zwww, *reinterpret_cast<const __m128 *>(negateMask1));
    tmp2 = _mm_add_ss(tmp2, g_vectorfConstants[HK_QUADREAL_1000]);
    const __m128 zDiagonal = _mm_sub_ss(_mm_sub_ss(g_vectorfConstants[HK_QUADREAL_1000], xx), yyzz);

    hkVector4f c0;
    c0.m_quad = _mm_sub_ps(tmp2, tmp1);
    rOut.setColumn<0>(c0);
    tmp1 = _mm_move_ss(tmp1, xx);
    hkVector4f c1;
    c1.m_quad = _mm_sub_ps(_mm_xor_ps(*reinterpret_cast<const __m128 *>(negateMask0), tmp2), tmp1);
    c1.m_quad = _mm_shuffle_ps(c1.m_quad, c1.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
    rOut.setColumn<1>(c1);
    hkVector4f c2;
    c2.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, c1.m_quad), zDiagonal, _MM_SHUFFLE(2, 0, 3, 1));
    rOut.setColumn<2>(c2);
}

template <>
__forceinline void hkVector4UtilImpl<float>::convertVector(const hkVector4f &v, hkVector4f &result) {
    result = v;
}

template <>
__forceinline void hkVector4UtilImpl<float>::convertVector(const hkVector4f &v, hkVector4d &result) {
    result.m_quad.xy = _mm_cvtps_pd(v.m_quad);
    result.m_quad.zw = hkVector4_AdvancedInterface::highToDoubles(v.m_quad);
}
