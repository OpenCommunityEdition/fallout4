#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <algorithm>
#include <utility>
#include <stdint.h>
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <intrin.h>

// @f4 0x141fbe420
// hkMath::quadAtan   hkssemathfuncs.inl:490
namespace f4m_141fbe430 {
// hkMath SSE constants (not in the symbol map; bound by address).
extern __declspec(align(16)) const int hkMath_hkSse_signMask[4];  // hkSse_signMask
extern __declspec(align(16)) const int hkMath_hkSse_piOver2[4];  // hkSse_piOver2
extern __declspec(align(16)) const int hkMath_hkSse_floatOne[4];  // hkSse_floatOne
extern __declspec(align(16)) const int hkMath_hkSse_floatTwo[4];  // hkSse_floatTwo

// quadAtan's polynomial coefficients (function-local statics a1..e0 in the SDK).
extern __declspec(align(16)) const int a1_f[4];  // a1
extern __declspec(align(16)) const int a0_f[4];  // a0
extern __declspec(align(16)) const int b1_f[4];  // b1
extern __declspec(align(16)) const int b0_f[4];  // b0
extern __declspec(align(16)) const int d1_f[4];  // d1
extern __declspec(align(16)) const int d0_f[4];  // d0
extern __declspec(align(16)) const int e1_f[4];  // e1
extern __declspec(align(16)) const int e0_f[4];  // e0

namespace hkMath {
    __forceinline __m128 __cdecl quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(*(__m128*)hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

    // Another out-of-line copy of quadAtan (the shared map gives that name to 0x141803180).
    __m128 __cdecl hkMath_quadAtan(const __m128& inX);
}

// src: PC_PDB_2019 0x141fbe430
__m128 __cdecl hkMath::hkMath_quadAtan(const __m128& inX)
{
    __m128 x = inX;

    __m128 sign = _mm_and_ps(*(__m128*)hkMath_hkSse_signMask, x);
    __m128 xabs = _mm_andnot_ps(*(__m128*)hkMath_hkSse_signMask, x);

    __m128 inv_x = hkMath::quadReciprocal(x);
    inv_x = _mm_xor_ps(inv_x, *(__m128*)hkMath_hkSse_signMask);

    __m128 select = _mm_cmpgt_ps(xabs, *(__m128*)hkMath_hkSse_floatOne);

    sign = _mm_or_ps(sign, *(__m128*)hkMath_hkSse_piOver2);
    __m128 bias = _mm_and_ps(sign, select);

    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);

    __m128 y = _mm_add_ps(_mm_mul_ps(z, *(__m128*)a1_f), *(__m128*)a0_f);
    __m128 z0 = _mm_add_ps(z, *(__m128*)b1_f);
    __m128 z1 = _mm_add_ps(z, *(__m128*)d1_f);
    __m128 z2 = _mm_add_ps(z, *(__m128*)e1_f);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), *(__m128*)b0_f);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), *(__m128*)d0_f);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), *(__m128*)e0_f);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

    return y0;
}
}   // namespace f4m_141fbe430

// @f4 0x141fbe690
// hkMath::quadSinCos   hkssemathfuncs.inl:1721
namespace f4m_141fbe6a0 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141fbe6a0
void quadSinCos_141fbe6a0(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace f4m_141fbe6a0

// @f4 0x141fbea30
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_141fbea40 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_f;   // linearLimit: below it hkMath_acos(x) == pi/2 - x
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

namespace hkMath {
__m128 hkMath_acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_f);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_f);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // hkMath_acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141fbea40

// @f4 0x141fbeb50
// hkaCompression::computePackedNurbsOffsets   hkasignedquaternion.cpp:1363
namespace f4m_141fbeb60 {
extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(void* self);
extern "C" char HK_flyingcolors_animation;

extern "C" void* hkaCompression_computePackedNurbsOffsets(void* base, uint32_t* offsets, uint32_t index, uint32_t extra)
{
    if (HK_flyingcolors_animation == 0) {
        hkaCheckKeycode();
        hkaProcessFlyingColors(&HK_flyingcolors_animation);
        if (HK_flyingcolors_animation == 0) {
            return nullptr;
        }
    }
    uint64_t off = offsets[index];
    uint64_t e = extra;
    e &= 0x7FFFFFFFULL;
    return reinterpret_cast<void*>(off + reinterpret_cast<uint64_t>(base) + e);
}
}   // namespace f4m_141fbeb60

// @f4 0x141fbebd0
// hkaSignedQuaternion::packSignedQuaternion16   hkasignedquaternion.cpp:88
namespace f4m_141fbebe0 {
extern "C" {
extern const __m128 DAT_142eab180;
extern const __m128i DAT_142eab340;
}

class hkaSignedQuaternion
{
public:
    static void packSignedQuaternion16(const hkQuaternionf* in, unsigned char* out);
};

// src: PC_PDB_2019 0x141fbebe0
void hkaSignedQuaternion::packSignedQuaternion16(const hkQuaternionf* in, unsigned char* out)
{
    static __declspec(align(16)) const hkUint32 two31[4] = { 0x4F000000, 0x4F000000, 0x4F000000, 0x4F000000 };
    const __m128 scaled = _mm_mul_ps(in->m_vec.getQuad(), g_vectorfConstants[HK_QUADREAL_7]);
    const __m128i overflow = _mm_castps_si128(_mm_cmple_ps(*reinterpret_cast<const __m128*>(&two31), scaled));
    const __m128i truncated = _mm_cvttps_epi32(scaled);
    const __m128i biased = _mm_add_epi32(_mm_xor_si128(overflow, truncated), DAT_142eab340);

    const __m128i low = _mm_and_si128(_mm_castps_si128(DAT_142eab180), biased);
    const __m128i high = _mm_andnot_si128(_mm_castps_si128(DAT_142eab180), _mm_slli_epi32(biased, 4));
    const __m128i nibbles = _mm_or_si128(high, low);
    const __m128i words = _mm_packs_epi32(nibbles, nibbles);
    const __m128i bytes = _mm_packus_epi16(words, words);

    unsigned char quantized[4];
    _mm_store_ss(reinterpret_cast<float*>(quantized), _mm_castsi128_ps(bytes));
    for (int i = 0; i < 2; ++i)
    {
        out[i] = quantized[i << 1] | quantized[i * 2 + 1];
    }
}
}   // namespace f4m_141fbebe0

// @f4 0x141fbed90
// hkaSignedQuaternion::packSignedQuaternion32   hkasignedquaternion.cpp:214
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_141fbeda0 {
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaSignedQuaternion {
public:
    static void packSignedQuaternion32(const hkQuaternionf* in, unsigned char* out8);
};

// src: PC_PDB_2019 0x141fbeda0
void hkaSignedQuaternion::packSignedQuaternion32(const hkQuaternionf* in, unsigned char* out8)
{
    hkUint32* output = reinterpret_cast<hkUint32*>(out8);
    if (in->m_vec.allExactlyEqualZero<3>()) {
        *output = 0;
        return;
    }
    *output = static_cast<hkUint32>(in->m_vec.lessZero().getMask()) << 28;

    hkVector4f axis;
    axis.setAbs(in->m_vec);
    hkSimdFloat32 w = axis.getComponent<3>();
    axis.normalize<3>();
    hkSimdFloat32 scale = hkSimdFloat32::getConstant<HK_QUADREAL_2>() / hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
    hkSimdFloat32 theta;
    theta.setFromFloat(hkMath::acos(axis.getComponent<2>().getReal()));
    hkSimdFloat32 rings;
    rings.setFromFloat(511.0f);
    int ring;
    (theta * scale * rings + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&ring);
    hkSimdFloat32 azimuth = hkVector4fUtil::atan2(axis);
    if (axis.allExactlyEqualZero<2>()) {
        azimuth.setZero();
    }
    hkSimdFloat32 radius;
    radius.setFromInt32(ring);
    int longitude;
    ((radius + radius) * (scale * azimuth) + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&longitude);
    *output |= longitude + ring * ring;
    hkSimdFloat32 magnitude = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - w;
    hkSimdFloat32 root = magnitude.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 steps;
    steps.setFromFloat(1023.0f);
    int quantizedW;
    (steps * root + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&quantizedW);
    *output |= static_cast<hkUint32>(quantizedW) << 18;
}
}   // namespace f4m_141fbeda0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

// @f4 0x141fbf4c0
// hkaSignedQuaternion::packSignedQuaternion128   hkasignedquaternion.cpp:464
namespace f4m_141fbf4d0 {
// Copies a 16-byte value from an aligned source to a possibly unaligned destination.
void hkaSignedQuaternion_packSignedQuaternion128(const float* src, float* dst)
{
    _mm_storeu_ps(dst, _mm_load_ps(src));
}
}   // namespace f4m_141fbf4d0

// @f4 0x141fbf4d0
// hkaSignedQuaternion::unpackSignedQuaternion16   hkasignedquaternion.cpp:480
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141fbf4e0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const hkVector4f DAT_1438284e0;
extern const hkVector4f DAT_1438285c0;

// src: PC_PDB_2019 0x141fbf4e0
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion16(unsigned char const* in, hkQuaternionf* out);
};

void hkaSignedQuaternion::unpackSignedQuaternion16(unsigned char const* in, hkQuaternionf* out)
{
    hkIntVector iv;
    iv.set(in[0] & 0x0f, in[0] >> 4, in[1] & 0x0f, in[1] >> 4);
    hkVector4f v;
    iv.convertS32ToF32(v);
    v.sub(DAT_1438284e0);
    v.mul(DAT_1438285c0);
    out->m_vec = v;
    out->normalize();
}
}   // namespace f4m_141fbf4e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141fbfd90
// hkaSignedQuaternion::unpackSignedQuaternion128   hkasignedquaternion.cpp:1252
namespace f4m_141fbfda0 {
// Four packed floats with no alignment guarantee.
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

// Loads the unaligned values into an aligned vector.
void hkaSignedQuaternion_unpackSignedQuaternion128(const Float4* source, __m128* destination)
{
    *destination = _mm_loadu_ps(&source->x);
}
}   // namespace f4m_141fbfda0

// @f4 0x141fbfdc0
// hkaSignedQuaternion::handleEndianSignedQuaternion32   hkasignedquaternion.cpp:1281
namespace f4m_141fbfdd0 {
inline void swapByte(char& a,char& b){char hi=b;char lo=a;a=hi;b=lo;} void hkaSignedQuaternion_handleEndianSignedQuaternion32(char* p){swapByte(p[0],p[3]);swapByte(p[1],p[2]);}
}   // namespace f4m_141fbfdd0

// @f4 0x141fbfe00
// hkaSignedQuaternion::handleEndianSignedQuaternion48   hkasignedquaternion.cpp:1298
namespace f4m_141fbfe10 {
// src: PC_PDB_2019 0x141fbfe10

struct Data { uint8_t bytes[6]; };

void hkaSignedQuaternion_handleEndianSignedQuaternion48(Data* p) {
    uint8_t* q = (uint8_t*)p;
    std::swap(q[0], q[1]);
    std::swap(q[2], q[3]);
    std::swap(q[4], q[5]);
}
}   // namespace f4m_141fbfe10

// @f4 0x141fbfe40
// hkaSignedQuaternion::handleEndianSignedQuaternion128   hkasignedquaternion.cpp:1308
namespace f4m_141fbfe50 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_141fbfe50

// @f4 0x141fc0130
// hkVector4UtilImpl<float>::sinCos   hkssevector4util.inl:47
namespace f4m_141fc0140 {
// src: PC_PDB_2019 0x141fc0140
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[16 * 4]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
void (__cdecl *g_ref)(const hkVector4f&, hkVector4f&) = &hkVector4UtilImpl<float>::sinCos;
}   // namespace f4m_141fc0140
