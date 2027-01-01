#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "Setting.h"

// @f4 0x14065ef80
// CombatFormulas::GetDamageSkillMultiplier   combatformulas.cpp:1176
namespace f4m_14065ef90 {
struct Object_14065ef90;

struct Object_14065ef90
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual unsigned char unk50();
};

extern float DAT_143728478;
extern float DAT_143728490;
extern float DAT_1437284a8;
extern float DAT_1437284c0;

float CombatFormulas_GetDamageSkillMultiplier(Object_14065ef90* apArg1, float apArg2)
{
    if (apArg1 != 0)
    {
        if (apArg1->unk50() != 0)
        {
            return ((DAT_1437284c0 - DAT_1437284a8) * (apArg2 * 0.01f)) + DAT_1437284a8;
        }
    }
    return ((DAT_143728490 - DAT_143728478) * (apArg2 * 0.01f)) + DAT_143728478;
}
}   // namespace f4m_14065ef90

// @f4 0x140660650
// CombatFormulas::GetKnockbackSpeed   combatformulas.cpp:1945
namespace f4m_140660660 {
extern float DAT_143728778;
extern const float DAT_142c66c1c;
extern float DAT_143728760;
extern float DAT_1437287a8;
extern float DAT_143728790;
// src: reasoned — evaluates an integer-scaled value with shared affine factors.
float EvaluateScaledIntegerValue(void *context, int32_t value) {
  (void)context;
  float factor = DAT_142c66c1c * DAT_143728778 + DAT_143728760;
  float result = static_cast<float>(value) * DAT_1437287a8 + DAT_143728790;
  return result * factor;
}
}   // namespace f4m_140660660

// @f4 0x1406606c0
// CombatFormulas::GetArrowGravity   combatformulas.cpp:1975
namespace f4m_1406606d0 {
extern "C" float DAT_143728880;
extern "C" float DAT_143728868;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143728958;

extern "C" float CombatFormulas_GetArrowGravity(float a, float b)
{
    float t = (DAT_143728868 - DAT_143728880 * b) * a + (DAT_142c48d60 - a) * DAT_143728958;
    return t >= 0.0f ? t : 0.0f;
}
}   // namespace f4m_1406606d0

// @f4 0x140660780
// CombatFormulas::GetArrowPowerSpeedMult   combatformulas.cpp:2033
namespace f4m_140660790 {
extern float DAT_143728910;
extern float DAT_142c48d60;
extern float DAT_143728928;

float CombatFormulas_GetArrowPowerSpeedMult(float value)
{
    return (value - DAT_143728910) / (DAT_142c48d60 - DAT_143728910) * (DAT_142c48d60 - DAT_143728928) + DAT_143728928;
}
}   // namespace f4m_140660790

// @f4 0x140660ae0
// CombatFormulas::CalcExplosionPower   combatformulas.cpp:1091
namespace f4m_140660af0 {
// The unit value.  src: reasoned name
extern "C" float DAT_142c48d60;

// Blends a value between two bounds and returns the falloff weight.
// src: reasoned name
float CombatFormulas_CalcExplosionPower(float value, float upper, float limit)
{
    if (value >= limit)
        return DAT_142c48d60;

    if (upper >= limit) {
        float t = (limit - value) / (upper - value);
        return DAT_142c48d60 - t * t;
    }

    return 0.0f;
}
}   // namespace f4m_140660af0

// @f4 0x140660b90
// CombatFormulas::GetGrenadeBounceTime   combatformulas.cpp:1146
namespace f4m_140660ba0 {
extern float DAT_1437293a8;
extern float DAT_1437293c0;

float CombatFormulas_GetGrenadeBounceTime()
{
    return ((DAT_1437293c0 - DAT_1437293a8) * 0.5f) + DAT_1437293a8;
}
}   // namespace f4m_140660ba0

// @f4 0x140660bc0
// CombatFormulas::GetBaseChanceToHitFromSize   combatformulas.cpp:1078
namespace f4m_140660bd0 {
// Does nothing (an empty override or callback).
void CombatFormulas_GetBaseChanceToHitFromSize()
{
}
}   // namespace f4m_140660bd0
