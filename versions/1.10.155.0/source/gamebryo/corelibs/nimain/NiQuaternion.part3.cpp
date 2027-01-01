#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba9650
// NiQuaternion::Snap   niquaternion.cpp:174
namespace f4m_141ba9660 {
extern const float DAT_142e14260;
extern const float DAT_142c48f30;

struct Quaternion
{
    float real;
    float i;
    float j;
    float k;

    void NiQuaternion_Snap();
};

inline void ClearSmallComponent(float& component, __m128 mask, __m128 threshold, __m128 zero)
{
    const __m128 value = _mm_load_ss(&component);
    if (!_mm_comigt_ss(_mm_and_ps(value, mask), threshold) && _mm_ucomineq_ss(value, zero))
        component = 0.0f;
}

void Quaternion::NiQuaternion_Snap()
{
    const __m128 mask = _mm_load_ss(&DAT_142c48f30);
    const __m128 threshold = _mm_load_ss(&DAT_142e14260);
    const __m128 zero = _mm_setzero_ps();
    ClearSmallComponent(i, mask, threshold, zero);
    ClearSmallComponent(j, mask, threshold, zero);
    ClearSmallComponent(k, mask, threshold, zero);
    ClearSmallComponent(real, mask, threshold, zero);
}
}   // namespace f4m_141ba9660
