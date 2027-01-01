#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1412414b0
// CombatAIFormulas::CalcCrouchChance   combataiformulas_rangedmovement.cpp:144
namespace f4m_1412414c0 {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float DAT_14371ee60;
extern "C" float DAT_14371ee48;
extern "C" float DAT_14371ee78;
extern "C" float DAT_142c48d60;

extern "C" float CombatAIFormulas_Interpolate(float, float, float);

struct Cls_1412414c0 {
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" float CombatAIFormulas_CalcCrouchChance(Cls_1412414c0* self)
{
    void* rax = Actor_GetCombatStyle(self);
    float f = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0xb0);
    float lerped = CombatAIFormulas_Interpolate(f, DAT_14371ee48, DAT_14371ee60);
    if ((self->flags & 0x3800U) == 0x800U) {
        return DAT_14371ee78 * lerped;
    }
    return DAT_142c48d60 * lerped;
}
}   // namespace f4m_1412414c0

// @f4 0x141241820
// CombatAIFormulas::CalcOptimalMaxRange   combataiformulas_rangedmovement.cpp:208
namespace f4m_141241830 {
struct Pair141241830 {
    Pair141241830() : first(0.0f), second(0.0f) {}
    float first;
    float second;
};
void CombatAIFormulas_CalcOptimalRanges(void* a, void* b, Pair141241830* out);

float CombatAIFormulas_CalcOptimalMaxRange(void* a, void* b)
{
    Pair141241830 pair;
    CombatAIFormulas_CalcOptimalRanges(a, b, &pair);
    return pair.second;
}
}   // namespace f4m_141241830
