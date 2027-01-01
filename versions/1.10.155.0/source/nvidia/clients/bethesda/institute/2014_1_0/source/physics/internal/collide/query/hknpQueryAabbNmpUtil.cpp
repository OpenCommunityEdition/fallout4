#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c4580
// hknpQueryAabbNmpUtil::resetNmp   hknpqueryaabbnmputil.cpp:28
namespace f4m_1417c4590 {
extern __m128 DAT_143828660;

struct Vec4Pair_1417c4590 {
    __m128 unk00;   
    __m128 unk10;   
};

void hknpQueryAabbNmpUtil_resetNmp(Vec4Pair_1417c4590* self) {
    __m128 a = DAT_143828660;
    __m128i mask = _mm_setzero_si128();
    self->unk10 = a;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 b = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    self->unk00 = _mm_xor_ps(b, self->unk10);
}
}   // namespace f4m_1417c4590

// @f4 0x1417c45b0
// hknpQueryAabbNmpUtil::checkNmpStillValid   hknpqueryaabbnmputil.cpp:45
namespace f4m_1417c45c0 {
struct Bounds_1417c45c0
{
    float lower[4];                     
    float upper[4];                     
};

bool hknpQueryAabbNmpUtil_checkNmpStillValid(const Bounds_1417c45c0* inner, const Bounds_1417c45c0* outer, uint8_t* counter)
{
    __m128 innerUpper = _mm_load_ps(inner->upper);
    __m128 outerLower = _mm_load_ps(outer->lower);
    uint32_t count = *counter;
    __m128 upperOk = _mm_cmple_ps(innerUpper, _mm_load_ps(outer->upper));
    __m128 lowerOk = _mm_cmple_ps(outerLower, _mm_load_ps(inner->lower));
    __m128 combined = _mm_and_ps(upperOk, lowerOk);

    if ((_mm_movemask_ps(combined) & 7) == 7 && count != 0)
    {
        uint8_t remaining = (uint8_t)count;
        --remaining;
        *counter = remaining;
        return true;
    }

    *counter = 0xff;
    return false;
}
}   // namespace f4m_1417c45c0

// @f4 0x1417c45f0
// hknpQueryAabbNmpUtil::checkOverlapWithNmp   hknpqueryaabbnmputil.cpp:33
namespace f4m_1417c4600 {
// src: PC_PDB_2019 0x1417c4600

struct hknpQueryAabbNmpUtil
{
	static unsigned int checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut);
};

unsigned int hknpQueryAabbNmpUtil::checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut)
{
	return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(targetAabb, *nmpInOut);
}
}   // namespace f4m_1417c4600

// @f4 0x1417c4660
// hknpQueryAabbNmpUtil::clearNmp   hknpqueryaabbnmputil.cpp:23
namespace f4m_1417c4670 {
extern __m128 DAT_143828660;

void hknpQueryAabbNmpUtil_clearNmp(__m128* out)
{
    __m128 v = DAT_143828660;
    __m128i mask = _mm_setzero_si128();
    out[0] = v;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 shuffled = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    out[1] = _mm_xor_ps(shuffled, out[0]);
}
}   // namespace f4m_1417c4670

// @f4 0x1417c4690
// hknpQueryAabbNmpUtil::calcTIMWithNmp   hknpqueryaabbnmputil.cpp:38
namespace f4m_1417c46a0 {
struct Vec_1417c46a0
{
    __m128 first;
    __m128 second;
};

__m128* hknpQueryAabbNmpUtil_calcTIMWithNmp(__m128* result, const Vec_1417c46a0* a, const Vec_1417c46a0* b)
{
    __m128* out = result;
    __m128 xmm0 = b->second;
    __m128 xmm2 = a->first;
    xmm0 = _mm_sub_ps(xmm0, a->second);
    xmm2 = _mm_sub_ps(xmm2, b->first);
    xmm2 = _mm_min_ps(xmm2, xmm0);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace f4m_1417c46a0

// @f4 0x1417c46d0
// hkAabbUtil::calcMinGap   hkaabbutil.inl:173
namespace f4m_1417c46e0 {
struct Vec_1417c46e0
{
    __m128 first;
    __m128 second;
};

__m128* hkAabbUtil_calcMinGap(__m128* result, const Vec_1417c46e0* a, const Vec_1417c46e0* b)
{
    __m128* out = result;
    __m128 xmm0 = b->second;
    __m128 xmm2 = a->first;
    xmm0 = _mm_sub_ps(xmm0, a->second);
    xmm2 = _mm_sub_ps(xmm2, b->first);
    xmm2 = _mm_min_ps(xmm2, xmm0);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace f4m_1417c46e0
