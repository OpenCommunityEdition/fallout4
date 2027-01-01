#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2f60
// `dynamic initializer for 'hkbTransitionEffect::Members''   hkbtransitioneffectreflection.cpp:94
namespace f4m_142ae2f70 {
extern uint64_t hkbTransitionEffectSelfTransitionModeEnum;
extern uint64_t DAT_143833940;
extern uint64_t hkbTransitionEffectEventModeEnum;
extern uint64_t DAT_143833968;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_143833940 = hkbTransitionEffectSelfTransitionModeEnum;
    DAT_143833968 = hkbTransitionEffectEventModeEnum;
}
}   // namespace f4m_142ae2f70

// @f4 0x142ae2f80
// `dynamic initializer for 'hkbTransitionEffectClass''   hkbtransitioneffectreflection.cpp:138
namespace f4m_142ae2f90 {
extern unsigned char hkbTransitionEffectEnums[];
extern unsigned char hkbTransitionEffect_Default[];
extern unsigned char hkbTransitionEffect_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbTransitionEffectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbTransitionEffectClass()
{
    hkClass_ctor(hkbTransitionEffectClass_f, "hkbTransitionEffect", hkbGeneratorClass, 168, 0, 0, hkbTransitionEffectEnums, 2, hkbTransitionEffect_Members, 6, hkbTransitionEffect_Default, 0, 0, 0);
}
}   // namespace f4m_142ae2f90
