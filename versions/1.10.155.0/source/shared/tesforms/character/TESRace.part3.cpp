#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140603bc0
// TESRace::GetOnCrippleGenericDebrisScale   tesrace.cpp:3286
namespace f4m_140603bd0 {
float TESRace_GetOnCrippleGenericDebrisScale(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x220);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0xc8);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603bd0

// @f4 0x140603ce0
// TESRace::GetDismemberGenericDebrisScale   tesrace.cpp:3391
namespace f4m_140603cf0 {
float TESRace_GetDismemberGenericDebrisScale(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x240);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0xb0);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603cf0

// @f4 0x140603e00
// TESRace::GetExplosionGenericDebrisScale   tesrace.cpp:3493
namespace f4m_140603e10 {
float TESRace_GetExplosionGenericDebrisScale(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x260);
    if (!(arg2 == 0)) {
        const float value131 = *reinterpret_cast<const float*>(arg2 + 0x98);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}
}   // namespace f4m_140603e10
