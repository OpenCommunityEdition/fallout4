#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f898a0
// hclPlaneShape::hclPlaneShape   hclplaneshape.cpp:19
namespace f4m_141f898b0 {
extern unsigned char DAT_142e8a5c8[];

uint64_t hclPlaneShape_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 1;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e8a5c8);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_storeu_ps(reinterpret_cast<float*>(arg1 + 0x20), value4);
    return arg1;
}
}   // namespace f4m_141f898b0
