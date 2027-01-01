#include "f4_common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <intrin.h>


// 1.10.163: 0x1428ff220
namespace f4m_1428ff220 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 CalcPackedPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_1428ff220

// 1.10.163: 0x1428ffaa0
namespace f4m_1428ffaa0 {
struct ImageHeader {
    int32_t width;
    int32_t height;
    int32_t size;
    uint32_t format;
};

int32_t FUN_1428ff2c0(void* context, void* data);
int32_t FUN_1428ffb10(void* context, void* data);

// Validates a 64x64 block image and decodes it by format.
int32_t FUN_1428ffaa0(void* context, void* data, const ImageHeader* header) {
    if (!data) {
        return 4;
    }
    if (header->width != 64 || header->height != 64) {
        return 1;
    }
    uint32_t format = header->format;
    int32_t bits = static_cast<uint8_t>(format) * 64;
    if (header->size < (bits + 7) / 8) {
        return 2;
    }
    switch (format) {
    case 8:
        return FUN_1428ff2c0(context, data);
    case 0x120:
        return FUN_1428ffb10(context, data);
    default:
        return 3;
    }
}
}   // namespace f4m_1428ffaa0
