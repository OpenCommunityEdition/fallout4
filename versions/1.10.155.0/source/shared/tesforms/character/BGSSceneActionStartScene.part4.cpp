#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1402c98d0
// BGSScene::GetMaxDialogueDistance   bgsscene.h:482
namespace f4m_1402c98e0 {
float BGSScene_GetMaxDialogueDistanceRaw(uint64_t);

extern float DAT_14371b558;

float BGSScene_GetMaxDialogueDistance(uint64_t arg1)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb0);
    const float callResult181 = BGSScene_GetMaxDialogueDistanceRaw((value41 != 0) ? value41 : arg1);
    if (callResult181 != _mm_cvtss_f32(_mm_setzero_ps())) {
        return callResult181;
    } else {
        const float value311 = DAT_14371b558;
        return value311;
    }
}
}   // namespace f4m_1402c98e0
