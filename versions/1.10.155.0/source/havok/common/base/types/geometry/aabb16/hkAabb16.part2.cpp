#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141915f00
// hkAabb16::setExtents   hkaabb16.cpp:16
namespace f4m_141915f10 {
struct Bounds16_141915f10 {
    __m128i values;                  
};

void hkAabb16_setExtents(Bounds16_141915f10* result, const Bounds16_141915f10* bounds, int count)
{
    __m128i minimum = bounds[0].values;
    __m128i maximum = minimum;
    if (count > 1) {
        ++bounds;
        uint64_t n = static_cast<uint32_t>(count - 1);
        do {
            minimum = _mm_min_epi16(minimum, bounds->values);
            maximum = _mm_max_epi16(maximum, bounds->values);
            ++bounds;
        } while (--n != 0);
    }
    result->values = maximum;
    _mm_store_sd(reinterpret_cast<double*>(&result->values), _mm_castsi128_pd(minimum));
}
}   // namespace f4m_141915f10

// @f4 0x141915f40
// hkAabb16::setExtentsOfCenters   hkaabb16.cpp:43
namespace f4m_141915f50 {
typedef uint16_t hkUint16;

class hkAabb16
{
public:
    void setExtentsOfCenters(const hkAabb16* aabbsIn, int numAabbsIn);

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

// The center of a 16-bit AABB: (min + max) / 2 per coordinate, in the low four words.
static inline __m128i centerOf(const hkAabb16& aabb)
{
    const __m128i a = _mm_load_si128(reinterpret_cast<const __m128i*>(&aabb));
    return _mm_srli_epi16(_mm_adds_epu16(_mm_shuffle_epi32(a, 0xfe), a), 1);
}

// Sets this to the bounding box of the centers of the numAabbsIn boxes (at least one).
// src: PC_PDB_2019 0x141915f50
void hkAabb16::setExtentsOfCenters(const hkAabb16* aabbsIn, int numAabbsIn)
{
    __m128i mi = centerOf(aabbsIn[0]);
    __m128i ma = mi;
    for (int i = 1; i < numAabbsIn; i++)
    {
        const __m128i c = centerOf(aabbsIn[i]);
        mi = _mm_min_epi16(mi, c);
        ma = _mm_max_epi16(ma, c);
    }
    _mm_store_sd(reinterpret_cast<double*>(m_min), _mm_castsi128_pd(mi));
    _mm_store_sd(reinterpret_cast<double*>(m_max), _mm_castsi128_pd(ma));
}
}   // namespace f4m_141915f50

// @f4 0x141915fa0
// hkIntVector::setPermutation<9011>   hksseintvector.inl:976
namespace f4m_141915fb0 {
void hkIntVector_setPermutation(__m128i* dest, const __m128i* src)
{
    __m128i value = _mm_shuffle_epi32(*src, 0xfe);
    _mm_store_si128(dest, value);
}
}   // namespace f4m_141915fb0

// @f4 0x141915fb0
// hkIntVector::setShiftRight16<1>   hksseintvector.inl:812
namespace f4m_141915fc0 {
void hkIntVector_setShiftRight16(__m128i* dest, const __m128i* src)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi16(value, 1);
    _mm_store_si128(dest, value);
}
}   // namespace f4m_141915fc0

// @f4 0x141915fc0
// hkIntVector::setAddSaturateU16   hksseintvector.inl:733
namespace f4m_141915fd0 {
void hkIntVector_setAddSaturateU16(uint16_t* dest, const uint16_t* a, const uint16_t* b)
{
    __m128i va = _mm_load_si128((const __m128i*)a);
    __m128i vb = _mm_load_si128((const __m128i*)b);
    _mm_store_si128((__m128i*)dest, _mm_adds_epu16(va, vb));
}
}   // namespace f4m_141915fd0
