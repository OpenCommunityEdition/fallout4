#pragma once
#include <emmintrin.h>

namespace hkIntVector_AdvancedInterface {

// N numbers, the components behind them are undefined.
template <int N, hkMathIoMode A>
struct unrollU32_load {
    static __forceinline void apply(__m128i &self, const unsigned int *__restrict p) {
        if (N == 1) {
            self = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(p)));
        } else if (N == 2) {
            self = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double *>(p)));
        } else if (N == 3) {
            self = _mm_setr_epi32(p[0], p[1], p[2], 0);
        } else if (A < HK_IO_SIMD_ALIGNED) {
            self = _mm_loadu_si128(reinterpret_cast<const __m128i *>(p));
        } else {
            self = _mm_load_si128(reinterpret_cast<const __m128i *>(p));
        }
    }
};

template <int N, hkMathIoMode A>
struct unrollU32_store {
    static __forceinline void apply(const __m128i &self, unsigned int *__restrict p) {
        if (N == 1) {
            _mm_store_ss(reinterpret_cast<float *>(p), _mm_castsi128_ps(self));
        } else if (N == 2) {
            _mm_store_sd(reinterpret_cast<double *>(p), _mm_castsi128_pd(self));
        } else if (N == 3) {
            _mm_store_sd(reinterpret_cast<double *>(p), _mm_castsi128_pd(self));
            _mm_store_ss(reinterpret_cast<float *>(p + 2), _mm_castsi128_ps(_mm_shuffle_epi32(self, _MM_SHUFFLE(2, 2, 2, 2))));
        } else if (A < HK_IO_SIMD_ALIGNED) {
            _mm_storeu_si128(reinterpret_cast<__m128i *>(p), self);
        } else {
            _mm_store_si128(reinterpret_cast<__m128i *>(p), self);
        }
    }
};

}  // namespace hkIntVector_AdvancedInterface

__forceinline void hkIntVector::loadAsFloat32BitRepresentation(const hkVector4f &v) {
    m_quad = _mm_castps_si128(v.m_quad);
}

__forceinline void hkIntVector::storeAsFloat32BitRepresentation(hkVector4f &vOut) const {
    vOut.m_quad = _mm_castsi128_ps(m_quad);
}

__forceinline void hkIntVector::setZero() {
    m_quad = _mm_setzero_si128();
}

__forceinline void hkIntVector::setAll(const int &i) {
    m_quad = _mm_set1_epi32(i);
}

__forceinline void hkIntVector::setFirstComponent(int value) {
    m_quad = _mm_cvtsi32_si128(value);
}

template <int I>
__forceinline void hkIntVector::setComponent(int value) {
    m_quad = I == 0 ? _mm_cvtsi32_si128(value) : _mm_insert_epi16(_mm_insert_epi16(m_quad, value, I * 2), value >> 16, I * 2 + 1);
}

__forceinline void hkIntVector::set(int x, int y, int z, int w) {
    m_quad = _mm_setr_epi32(x, y, z, w);
}

template <int I>
__forceinline int hkIntVector::getComponent() const {
    return I == 0 ? _mm_cvtsi128_si32(m_quad) : _mm_cvtsi128_si32(_mm_shuffle_epi32(m_quad, _MM_SHUFFLE(I, I, I, I)));
}

template <int I>
__forceinline unsigned char hkIntVector::getU8() const {
    return reinterpret_cast<const unsigned char *>(&m_quad)[I];
}

template <int I>
__forceinline unsigned short hkIntVector::getU16() const {
    return static_cast<unsigned short>(_mm_extract_epi16(m_quad, I));
}

template <int I>
__forceinline unsigned int hkIntVector::getU32() const {
    return static_cast<unsigned int>(getComponent<I>());
}

__forceinline unsigned int hkIntVector::getU32(int idx) const {
    return reinterpret_cast<const unsigned int *>(&m_quad)[idx];
}

__forceinline int hkIntVector::getComponent(int i) const {
    switch (i) {
    case 3:
        return getComponent<3>();
    case 2:
        return getComponent<2>();
    case 1:
        return getComponent<1>();
    default:
        return getComponent<0>();
    }
}

template <int N, hkMathIoMode A>
__forceinline void hkIntVector::load(const unsigned int *p) {
    hkIntVector_AdvancedInterface::unrollU32_load<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkIntVector::load(const unsigned int *p) {
    hkIntVector_AdvancedInterface::unrollU32_load<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N>
__forceinline void hkIntVector::loadNotAligned(const unsigned int *p) {
    hkIntVector_AdvancedInterface::unrollU32_load<N, HK_IO_BYTE_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkIntVector::store(unsigned int *p) const {
    hkIntVector_AdvancedInterface::unrollU32_store<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkIntVector::store(unsigned int *p) const {
    hkIntVector_AdvancedInterface::unrollU32_store<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N>
__forceinline void hkIntVector::storeNotAligned(unsigned int *p) const {
    hkIntVector_AdvancedInterface::unrollU32_store<N, HK_IO_BYTE_ALIGNED>::apply(m_quad, p);
}

__forceinline const hkVector4fComparison hkIntVector::compareLessThanS32(const hkIntVector &a) const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmplt_epi32(m_quad, a.m_quad)));
}

__forceinline const hkVector4fComparison hkIntVector::lessZeroS32() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmplt_epi32(m_quad, _mm_setzero_si128())));
}

__forceinline const hkVector4fComparison hkIntVector::greaterZeroS32() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmpgt_epi32(m_quad, _mm_setzero_si128())));
}

__forceinline const hkVector4fComparison hkIntVector::equalZeroS32() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmpeq_epi32(m_quad, _mm_setzero_si128())));
}

__forceinline const hkVector4fComparison hkIntVector::greaterEqualS32(const hkIntVector &a) const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_or_si128(_mm_cmpgt_epi32(m_quad, a.m_quad), _mm_cmpeq_epi32(a.m_quad, m_quad))));
}

__forceinline const hkVector4fComparison hkIntVector::compareEqualS32(const hkIntVector &a) const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmpeq_epi32(a.m_quad, m_quad)));
}

__forceinline const hkVector4fComparison hkIntVector::equalS32(const hkIntVector &a) const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmpeq_epi32(a.m_quad, m_quad)));
}

__forceinline void hkIntVector::setNot(const hkIntVector &a) {
    const __m128i zero = _mm_setzero_si128();
    m_quad = _mm_xor_si128(a.m_quad, _mm_cmpeq_epi32(zero, zero));
}

__forceinline void hkIntVector::setOr(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_or_si128(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAnd(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_and_si128(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setXor(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_xor_si128(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAndNot(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_andnot_si128(b.m_quad, a.m_quad);
}

__forceinline void hkIntVector::setCompareGreaterS16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_cmpgt_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setSubU16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_sub_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAddU16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_add_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setSubU32(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_sub_epi32(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setSubS32(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_sub_epi32(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAddS32(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_add_epi32(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAddU32(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_add_epi32(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAddU64(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_add_epi64(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setSubU64(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_sub_epi64(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAddSaturateS16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_adds_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setAddSaturateU16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_adds_epu16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setSubSaturateS16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_subs_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setSubSaturateU16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_subs_epu16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMinU8(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_min_epu8(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMinS32(const hkIntVector &a, const hkIntVector &b) {
    const __m128i isLess = _mm_cmplt_epi32(a.m_quad, b.m_quad);
    m_quad = _mm_or_si128(_mm_and_si128(a.m_quad, isLess), _mm_andnot_si128(isLess, b.m_quad));
}

__forceinline void hkIntVector::setMaxS32(const hkIntVector &a, const hkIntVector &b) {
    const __m128i isGreater = _mm_cmpgt_epi32(a.m_quad, b.m_quad);
    m_quad = _mm_or_si128(_mm_and_si128(a.m_quad, isGreater), _mm_andnot_si128(isGreater, b.m_quad));
}

__forceinline void hkIntVector::setMinS16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_min_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMaxS16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_max_epi16(a.m_quad, b.m_quad);
}

template <int I>
__forceinline void hkIntVector::setShiftLeft16(const hkIntVector &a) {
    m_quad = _mm_slli_epi16(a.m_quad, I);
}

template <int I>
__forceinline void hkIntVector::setShiftRight16(const hkIntVector &a) {
    m_quad = _mm_srli_epi16(a.m_quad, I);
}

template <int I>
__forceinline void hkIntVector::setShiftLeft32(const hkIntVector &a) {
    m_quad = _mm_slli_epi32(a.m_quad, I);
}

template <int I>
__forceinline void hkIntVector::setShiftRight32(const hkIntVector &a) {
    m_quad = _mm_srli_epi32(a.m_quad, I);
}

// The bytes are numbered from the highest here.
template <int I>
__forceinline void hkIntVector::setShiftLeft128(const hkIntVector &a) {
    m_quad = _mm_srli_si128(a.m_quad, I);
}

template <int I>
__forceinline void hkIntVector::setShiftRight128(const hkIntVector &a) {
    m_quad = _mm_slli_si128(a.m_quad, I);
}

template <int I>
__forceinline void hkIntVector::setShiftRightS32(const hkIntVector &a) {
    m_quad = _mm_srai_epi32(a.m_quad, I);
}

__forceinline void hkIntVector::setShiftLeft32(const hkIntVector &a, int shift) {
    m_quad = _mm_sll_epi32(a.m_quad, _mm_cvtsi32_si128(shift));
}

__forceinline void hkIntVector::setShiftRight32(const hkIntVector &a, int shift) {
    m_quad = _mm_srl_epi32(a.m_quad, _mm_cvtsi32_si128(shift));
}

__forceinline void hkIntVector::setMergeHead32(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_unpacklo_epi32(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMergeTail32(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_unpackhi_epi32(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMergeHead16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_unpacklo_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMergeTail16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_unpackhi_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMergeHead8(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_unpacklo_epi8(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setMergeTail8(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_unpackhi_epi8(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setConvertU32ToU16(const hkIntVector &a, const hkIntVector &b) {
    // the numbers become signed ones, which do not saturate then
    const __m128i as = _mm_srai_epi32(_mm_slli_epi32(a.m_quad, 16), 16);
    const __m128i bs = _mm_srai_epi32(_mm_slli_epi32(b.m_quad, 16), 16);
    m_quad = _mm_packs_epi32(as, bs);
}

__forceinline void hkIntVector::setConvertSaturateS32ToS16(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_packs_epi32(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setConvertSaturateS16ToU8(const hkIntVector &a, const hkIntVector &b) {
    m_quad = _mm_packus_epi16(a.m_quad, b.m_quad);
}

__forceinline void hkIntVector::setConvertLowerU16ToU32(const hkIntVector &a) {
    m_quad = _mm_unpacklo_epi16(a.m_quad, _mm_setzero_si128());
}

__forceinline void hkIntVector::setConvertUpperU16ToU32(const hkIntVector &a) {
    m_quad = _mm_unpackhi_epi16(a.m_quad, _mm_setzero_si128());
}

template <hkVectorPermutation::Permutation P>
__forceinline void hkIntVector::setPermutation(const hkIntVector &a) {
    m_quad = _mm_shuffle_epi32(a.m_quad, _MM_SHUFFLE(P & 3, (P >> 4) & 3, (P >> 8) & 3, (P >> 12) & 3));
}

__forceinline void hkIntVector::setPermuteU8(const hkIntVector &a, const hkIntVector &mask) {
    hkQuadUcharUnion result;
    for (int i = 0; i < 16; i++) {
        result.u[i] = reinterpret_cast<const unsigned char *>(&a.m_quad)[reinterpret_cast<const unsigned char *>(&mask.m_quad)[i]];
    }
    m_quad = result.q;
}

template <int I>
__forceinline void hkIntVector::splatImmediate32() {
    m_quad = _mm_set1_epi32(I);
}

template <>
__forceinline void hkIntVector::splatImmediate32<-1>() {
    const __m128i zero = _mm_setzero_si128();
    m_quad = _mm_cmpeq_epi32(zero, zero);
}

template <int I>
__forceinline void hkIntVector::setBroadcast(const hkIntVector &a) {
    m_quad = _mm_shuffle_epi32(a.m_quad, _MM_SHUFFLE(I, I, I, I));
}

__forceinline void hkIntVector::convertU32ToF32(hkVector4f &vOut) const {
    static const __declspec(align(16)) unsigned int two16[4] = {0x47800000, 0x47800000, 0x47800000, 0x47800000};
    const __m128 high = _mm_cvtepi32_ps(_mm_srli_epi32(m_quad, 16));
    const __m128 low = _mm_cvtepi32_ps(_mm_srli_epi32(_mm_slli_epi32(m_quad, 16), 16));
    vOut.m_quad = _mm_add_ps(_mm_mul_ps(high, *reinterpret_cast<const __m128 *>(two16)), low);
}

__forceinline void hkIntVector::convertS32ToF32(hkVector4f &vOut) const {
    vOut.m_quad = _mm_cvtepi32_ps(m_quad);
}

__forceinline void hkIntVector::convertS32ToF32(hkVector4d &vOut) const {
    vOut.m_quad.xy = _mm_cvtepi32_pd(m_quad);
    vOut.m_quad.zw = _mm_cvtepi32_pd(_mm_shuffle_epi32(m_quad, _MM_SHUFFLE(1, 0, 3, 2)));
}

__forceinline void hkIntVector::setConvertF32toU32(const hkVector4f &vIn) {
    // 2^31 is subtracted from what is too large for the instruction, and added to the integer. What is too large for the integer has all bits.
    static const __declspec(align(16)) unsigned int two31[4] = {0x4f000000, 0x4f000000, 0x4f000000, 0x4f000000};
    const __m128 f = *reinterpret_cast<const __m128 *>(two31);
    const __m128 two32 = _mm_add_ps(f, f);
    const __m128 overflow = _mm_cmple_ps(f, vIn.m_quad);
    const __m128 subval = _mm_and_ps(f, overflow);
    const __m128 overflow2 = _mm_cmple_ps(two32, vIn.m_quad);
    const __m128i addval = _mm_slli_epi32(_mm_castps_si128(overflow), 31);
    const __m128 v = _mm_max_ps(_mm_sub_ps(vIn.m_quad, subval), _mm_setzero_ps());
    const __m128i result = _mm_add_epi32(_mm_cvttps_epi32(v), addval);
    m_quad = _mm_or_si128(result, _mm_castps_si128(overflow2));
}

__forceinline void hkIntVector::setConvertF32toS32(const hkVector4f &vIn) {
    static const __declspec(align(16)) unsigned int two31[4] = {0x4f000000, 0x4f000000, 0x4f000000, 0x4f000000};
    const __m128i overflow = _mm_castps_si128(_mm_cmple_ps(*reinterpret_cast<const __m128 *>(two31), vIn.m_quad));
    const __m128i result = _mm_cvttps_epi32(vIn.m_quad);
    m_quad = _mm_xor_si128(overflow, result);
}

__forceinline void hkIntVector::setConvertF32toS32(const hkVector4d &vIn) {
    static const __declspec(align(16)) unsigned __int64 two31[2] = {0x41e0000000000000, 0x41e0000000000000};
    const __m128d limit = *reinterpret_cast<const __m128d *>(two31);
    const __m128i overflowXY = _mm_shuffle_epi32(_mm_castpd_si128(_mm_cmple_pd(limit, vIn.m_quad.xy)), _MM_SHUFFLE(2, 0, 2, 0));
    const __m128i overflowZW = _mm_shuffle_epi32(_mm_castpd_si128(_mm_cmple_pd(limit, vIn.m_quad.zw)), _MM_SHUFFLE(2, 0, 2, 0));
    const __m128i xy = _mm_xor_si128(overflowXY, _mm_cvttpd_epi32(vIn.m_quad.xy));
    const __m128i zw = _mm_xor_si128(overflowZW, _mm_cvttpd_epi32(vIn.m_quad.zw));
    m_quad = _mm_castps_si128(_mm_movelh_ps(_mm_castsi128_ps(xy), _mm_castsi128_ps(zw)));
}

__forceinline void hkIntVector::broadcastComponentAtVectorMax(const hkVector4f &vIn) {
    // x and y are compared with y and z, the larger one with z and w: the integer goes with it
    __m128 v0 = vIn.m_quad;
    const __m128 v1 = _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(0, 3, 2, 1));
    const __m128i i1 = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(0, 3, 2, 1));
    const __m128i isNext = _mm_castps_si128(_mm_cmple_ps(v0, v1));
    const __m128i i2 = _mm_or_si128(_mm_and_si128(i1, isNext), _mm_andnot_si128(isNext, m_quad));
    v0 = _mm_max_ps(v1, v0);
    const __m128i isLast = _mm_castps_si128(_mm_cmple_ps(v0, _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(2, 2, 2, 2))));
    const __m128i i3 = _mm_shuffle_epi32(i2, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128i r = _mm_or_si128(_mm_and_si128(i3, isLast), _mm_andnot_si128(isLast, i2));
    m_quad = _mm_shuffle_epi32(r, _MM_SHUFFLE(0, 0, 0, 0));
}

__forceinline int hkIntVector::getComponentAtVectorMax(const hkVector4f &vIn) const {
    // x and y are compared with y and z, the larger one with z and w: the integer goes with it
    __m128 v0 = vIn.m_quad;
    const __m128 v1 = _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(0, 3, 2, 1));
    const __m128i i1 = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(0, 3, 2, 1));
    const __m128i isNext = _mm_castps_si128(_mm_cmple_ps(v0, v1));
    const __m128i i2 = _mm_or_si128(_mm_and_si128(i1, isNext), _mm_andnot_si128(isNext, m_quad));
    v0 = _mm_max_ps(v1, v0);
    const __m128i isLast = _mm_castps_si128(_mm_cmple_ps(v0, _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(2, 2, 2, 2))));
    const __m128i i3 = _mm_shuffle_epi32(i2, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128i r = _mm_or_si128(_mm_and_si128(i3, isLast), _mm_andnot_si128(isLast, i2));
    return _mm_cvtsi128_si32(r);
}

__forceinline int hkIntVector::getFirstComponentAtVectorMax(const hkVector4f &vIn) const {
    // x and y are compared with y and z, the larger one with z and w: the integer goes with it
    __m128 v0 = vIn.m_quad;
    const __m128 v1 = _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(0, 3, 2, 1));
    const __m128i i1 = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(0, 3, 2, 1));
    const __m128i isNext = _mm_castps_si128(_mm_cmplt_ps(v0, v1));
    const __m128i i2 = _mm_or_si128(_mm_and_si128(i1, isNext), _mm_andnot_si128(isNext, m_quad));
    v0 = _mm_max_ps(v1, v0);
    const __m128i isLast = _mm_castps_si128(_mm_cmplt_ps(v0, _mm_shuffle_ps(v0, v0, _MM_SHUFFLE(2, 2, 2, 2))));
    const __m128i i3 = _mm_shuffle_epi32(i2, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128i r = _mm_or_si128(_mm_and_si128(i3, isLast), _mm_andnot_si128(isLast, i2));
    return _mm_cvtsi128_si32(r);
}

__forceinline void hkIntVector::setSelect(const hkVector4fComparison &comp, const hkIntVector &trueValue, const hkIntVector &falseValue) {
    const __m128i mask = _mm_castps_si128(comp.m_mask);
    m_quad = _mm_or_si128(_mm_and_si128(mask, trueValue.m_quad), _mm_andnot_si128(mask, falseValue.m_quad));
}

template <int M>
__forceinline void hkIntVector::setSelect(const hkIntVector &trueValue, const hkIntVector &falseValue) {
    hkVector4fComparison comp;
    comp.set<M>();
    setSelect(comp, trueValue, falseValue);
}

template <>
__forceinline void hkIntVector::setSelect<1>(const hkIntVector &trueValue, const hkIntVector &falseValue) {
    m_quad = _mm_castps_si128(_mm_move_ss(_mm_castsi128_ps(falseValue.m_quad), _mm_castsi128_ps(trueValue.m_quad)));
}

template <>
__forceinline void hkIntVector::setSelect<3>(const hkIntVector &trueValue, const hkIntVector &falseValue) {
    m_quad = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(trueValue.m_quad), _mm_castsi128_ps(falseValue.m_quad), _MM_SHUFFLE(3, 2, 1, 0)));
}

template <>
__forceinline void hkIntVector::setSelect<7>(const hkIntVector &trueValue, const hkIntVector &falseValue) {
    const __m128 zw = _mm_unpackhi_ps(_mm_castsi128_ps(trueValue.m_quad), _mm_castsi128_ps(falseValue.m_quad));
    m_quad = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(trueValue.m_quad), zw, _MM_SHUFFLE(3, 0, 1, 0)));
}

template <int vectorConstant>
__forceinline const hkIntVector &hkIntVector::getConstant() {
    return reinterpret_cast<const hkIntVector &>(g_intVectorConstants[vectorConstant]);
}

__forceinline const hkIntVector &hkIntVector::getConstant(hkIntVectorConstant vectorConstant) {
    return reinterpret_cast<const hkIntVector &>(g_intVectorConstants[vectorConstant]);
}

__forceinline void hkIntVector::setCombineHead16To32(const hkIntVector &highShorts, const hkIntVector &lowShorts) {
    m_quad = _mm_unpacklo_epi16(lowShorts.m_quad, highShorts.m_quad);
}

__forceinline void hkIntVector::setSplit8To32(const hkIntVector &bytes) {
    hkIntVector zero;
    zero.setZero();
    hkIntVector i16;
    i16.setCombineHead8To16(zero, bytes);
    setCombineHead16To32(zero, i16);
}

__forceinline void hkIntVector::setCombineTail16To32(const hkIntVector &highShorts, const hkIntVector &lowShorts) {
    m_quad = _mm_unpackhi_epi16(lowShorts.m_quad, highShorts.m_quad);
}

__forceinline void hkIntVector::setCombineHead8To16(const hkIntVector &highBytes, const hkIntVector &lowBytes) {
    m_quad = _mm_unpacklo_epi8(lowBytes.m_quad, highBytes.m_quad);
}

__forceinline void hkIntVector::setCombineTail8To16(const hkIntVector &highBytes, const hkIntVector &lowBytes) {
    m_quad = _mm_unpackhi_epi8(lowBytes.m_quad, highBytes.m_quad);
}

template <>
__forceinline void hkIntVector::setNegS32<4>(const hkIntVector &a) {
    m_quad = _mm_sub_epi32(_mm_setzero_si128(), a.m_quad);
}

template <>
__forceinline void hkIntVector::setHorizontalMinS32<3>(const hkIntVector &a) {
    hkIntVector x;
    hkIntVector y;
    hkIntVector z;
    y.setBroadcast<1>(a);
    x.setBroadcast<0>(a);
    z.setBroadcast<2>(a);
    x.setMinS32(x, y);
    setMinS32(x, z);
}

template <>
__forceinline void hkIntVector::setHorizontalMinS32<4>(const hkIntVector &a) {
    hkIntVector b;
    b.setPermutation<hkVectorPermutation::ZWXY>(a);
    b.setMinS32(b, a);
    hkIntVector c;
    c.setPermutation<hkVectorPermutation::YXWZ>(b);
    setMinS32(b, c);
}

template <int N>
__forceinline int hkIntVector::horizontalMinS32() const {
    hkIntVector m;
    m.setHorizontalMinS32<N>(*this);
    return m.getComponent<0>();
}

template <>
__forceinline void hkIntVector::setHorizontalMaxS32<3>(const hkIntVector &a) {
    hkIntVector x;
    hkIntVector y;
    hkIntVector z;
    y.setBroadcast<1>(a);
    x.setBroadcast<0>(a);
    z.setBroadcast<2>(a);
    x.setMaxS32(x, y);
    setMaxS32(x, z);
}

template <>
__forceinline void hkIntVector::setHorizontalMaxS32<4>(const hkIntVector &a) {
    hkIntVector b;
    b.setPermutation<hkVectorPermutation::ZWXY>(a);
    b.setMaxS32(b, a);
    hkIntVector c;
    c.setPermutation<hkVectorPermutation::YXWZ>(b);
    setMaxS32(b, c);
}

template <int N>
__forceinline int hkIntVector::horizontalMaxS32() const {
    hkIntVector m;
    m.setHorizontalMaxS32<N>(*this);
    return m.getComponent<0>();
}

template <>
__forceinline int hkIntVector::horizontalXorS32<4>() const {
    const __m128i pairs = _mm_xor_si128(_mm_shuffle_epi32(m_quad, _MM_SHUFFLE(1, 0, 3, 2)), m_quad);
    return _mm_cvtsi128_si32(_mm_xor_si128(_mm_shuffle_epi32(pairs, _MM_SHUFFLE(2, 3, 0, 1)), pairs));
}

template <>
__forceinline void hkIntVector::setSortS32<2, HK_SORT_ASCENDING>(const hkIntVector &a) {
    hkIntVector b;
    b.setPermutation<hkVectorPermutation::YXZW>(a);
    hkIntVector min;
    min.setMinS32(b, a);
    hkIntVector max;
    max.setMaxS32(b, a);
    setSelect<hkVector4ComparisonMask::MASK_X>(min, max);
}

template <>
__forceinline void hkIntVector::setSortS32<3, HK_SORT_ASCENDING>(const hkIntVector &a) {
    // x with y, x with z, y with z
    __m128i v = a.m_quad;
    {
        const __m128i isGreater = _mm_cmpgt_epi32(_mm_shuffle_epi32(v, _MM_SHUFFLE(2, 2, 0, 0)), _mm_shuffle_epi32(v, _MM_SHUFFLE(3, 3, 1, 1)));
        v = _mm_or_si128(_mm_and_si128(_mm_shuffle_epi32(v, _MM_SHUFFLE(3, 2, 0, 1)), isGreater), _mm_andnot_si128(isGreater, v));
    }
    {
        const __m128i isGreater = _mm_cmpgt_epi32(_mm_shuffle_epi32(v, _MM_SHUFFLE(1, 0, 1, 0)), _mm_shuffle_epi32(v, _MM_SHUFFLE(3, 2, 3, 2)));
        v = _mm_or_si128(_mm_and_si128(_mm_shuffle_epi32(v, _MM_SHUFFLE(3, 0, 1, 2)), isGreater), _mm_andnot_si128(isGreater, v));
    }
    {
        const __m128i isGreater = _mm_cmpgt_epi32(_mm_shuffle_epi32(v, _MM_SHUFFLE(3, 1, 1, 0)), _mm_shuffle_epi32(v, _MM_SHUFFLE(3, 2, 2, 0)));
        v = _mm_or_si128(_mm_and_si128(_mm_shuffle_epi32(v, _MM_SHUFFLE(3, 1, 2, 0)), isGreater), _mm_andnot_si128(isGreater, v));
    }
    m_quad = v;
}

__forceinline void hkIntVector::setMul(const hkIntVector &a, const hkIntVector &b) {
    const __m128i even = _mm_mul_epu32(b.m_quad, a.m_quad);
    const __m128i odd = _mm_mul_epu32(_mm_srli_si128(b.m_quad, 4), _mm_srli_si128(a.m_quad, 4));
    m_quad = _mm_unpacklo_epi32(_mm_shuffle_epi32(even, _MM_SHUFFLE(0, 0, 2, 0)), _mm_shuffle_epi32(odd, _MM_SHUFFLE(0, 0, 2, 0)));
}

__forceinline void hkIntVector::setAbsS32(const hkIntVector &a) {
    const __m128i sign = _mm_srai_epi32(a.m_quad, 31);
    m_quad = _mm_sub_epi32(_mm_xor_si128(a.m_quad, sign), sign);
}

__forceinline void hkIntVector::setFlipSignS32(const hkIntVector &a, const hkVector4fComparison &mask) {
    const __m128i m = _mm_castps_si128(mask.m_mask);
    const __m128i one = _mm_and_si128(getConstant<HK_QUADINT_1>().m_quad, m);
    m_quad = _mm_add_epi32(_mm_xor_si128(a.m_quad, m), one);
}
