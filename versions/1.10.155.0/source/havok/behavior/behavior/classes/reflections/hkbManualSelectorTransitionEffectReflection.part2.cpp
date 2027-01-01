#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142afdb80
// `dynamic initializer for 'hkbManualSelectorTransitionEffectClass''   hkbmanualselectortransitioneffectreflection.cpp:127
namespace f4m_142afdb90 {
extern unsigned char hkbManualSelectorTransitionEffect_Members[];
extern unsigned char hkbManualSelectorTransitionEffect_Attributes[];
extern unsigned char hkbManualSelectorTransitionEffect_Default[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbManualSelectorTransitionEffectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, void*, int, int);

void init_hkbManualSelectorTransitionEffectClass()
{
    hkClass_ctor(hkbManualSelectorTransitionEffectClass_f, "hkbManualSelectorTransitionEffect", hkbTransitionEffectClass, 232, 0, 0, 0, 0, hkbManualSelectorTransitionEffect_Members, 7, hkbManualSelectorTransitionEffect_Default, hkbManualSelectorTransitionEffect_Attributes, 0, 0);
}
}   // namespace f4m_142afdb90
