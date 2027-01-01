#include "f4_common.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14123ec30
// CombatAIFormulas::CalcOptimalRangeMult   combataiformulas_misc.cpp:114
#pragma push_macro("VPAD10")
#pragma push_macro("VPAD50")
namespace f4m_14123ec40 {
// src: PC_PDB_2019 0x14123ec40

extern const float DAT_14371cc70;
extern const float DAT_14371cc88;
extern const float DAT_14371cca0;
extern const float DAT_14371ccb8;
extern const float DAT_14371ccd0;
extern const float DAT_14371cce8;
extern const float DAT_14371cd00;
extern const float DAT_14371cd18;
extern const float DAT_14371cd30;
extern const float DAT_14371cd48;
extern const unsigned int DAT_14371cd60;

class Actor;
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);
float CombatAIFormulas_CalcDefensiveMultOffset(Actor* apActor);

class TESCombatStyle {
public:
    uint64_t f00[0xb8 / 8];
    float fB8;
};

struct Slot790Ret {
    uint64_t f00[0x30 / 8];
    unsigned int ui30;
};

struct Actor328Sub48 {
    uint64_t f00[0x54 / 8];
    uint32_t f50;
    float f54;
};

struct Actor328 {
    uint64_t f00[0x48 / 8];
    Actor328Sub48* p48;
};

#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()
#define VPAD50(n) VPAD10(n##0); VPAD10(n##1); VPAD10(n##2); VPAD10(n##3); VPAD10(n##4)

class Actor {
public:
    virtual ~Actor();
    VPAD50(a); VPAD50(b); VPAD50(c); VPAD50(d);
    VPAD10(e); VPAD10(f); VPAD10(g); VPAD10(h);
    virtual void v_last();
    virtual Slot790Ret* GetSlot790();

    uint64_t f08[(0x328 - 0x08) / 8];
    Actor328* p328;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatAIFormulas {
public:
    static float CalcDefensiveMultOffset(Actor* apActor);
    static float Interpolate(float afT, float afMin, float afMid, float afMax);
    static float CalcOptimalRangeMult(Actor* apActor);
};

// src: PC_PDB_2019 0x14123ec40
float CombatAIFormulas::CalcOptimalRangeMult(Actor* apActor)
{
    TESCombatStyle* pStyle = apActor->GetCombatStyle();
    float fDefMult = Interpolate(
        CombatAIFormulas_CalcDefensiveMultOffset(apActor),
        DAT_14371cc70,
        DAT_14371cc88,
        DAT_14371cca0);
    float fStyleMult = Interpolate(
        pStyle->fB8 * 2.0f - 1.0f,
        DAT_14371ccb8,
        DAT_14371ccd0,
        DAT_14371cce8);
    float fExtraMult = 1.0f;
    if (apActor->p328 && apActor->GetSlot790()->ui30 >= DAT_14371cd60) {
        fExtraMult = MapRangeClamped(
            apActor->p328->p48->f54,
            DAT_14371cd00,
            DAT_14371cd18,
            DAT_14371cd30,
            DAT_14371cd48);
    }
    return fStyleMult * fDefMult * fExtraMult;
}
}   // namespace f4m_14123ec40
#pragma pop_macro("VPAD10")
#pragma pop_macro("VPAD50")

// @f4 0x14123f080
// CombatAIFormulas::CalcPathRefLocationUpdateTime   combataiformulas_misc.cpp:206
namespace f4m_14123f090 {
extern float DAT_143724278;
extern float DAT_1437242a8;
extern float DAT_143724290;
extern float DAT_143724260;

float CombatUtilities_CalculateDistanceSquared(void* self);
float CombatAIFormulas_Interpolate_2(float a, float b, float c, float d, float e);

float CombatAIFormulas_CalcPathRefLocationUpdateTime(void* self)
{
    float a = CombatUtilities_CalculateDistanceSquared(self);
    return CombatAIFormulas_Interpolate_2(a, DAT_143724290 * DAT_143724290, DAT_1437242a8 * DAT_1437242a8, DAT_143724260, DAT_143724278);
}
}   // namespace f4m_14123f090

// @f4 0x14123f0d0
// CombatAIFormulas::CalcAvoidThreatChance   combataiformulas_misc.cpp:216
namespace f4m_14123f0e0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate_3(float value, float low, float high);
extern float DAT_143722e68;
extern float DAT_143722e80;

// src: reasoned name (passes the float at offset 0x44 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143722e68 and DAT_143722e80, on to CombatAIFormulas_Interpolate_3).
float CombatAIFormulas_CalcAvoidThreatChance(void* object)
{
    return CombatAIFormulas_Interpolate_3(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x44), DAT_143722e68, DAT_143722e80);
}
}   // namespace f4m_14123f0e0

// @f4 0x14123f100
// CombatAIFormulas::CalcDodgeChance   combataiformulas_misc.cpp:227
namespace f4m_14123f110 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate_3(float value, float low, float high);
extern float DAT_143723060;
extern float DAT_143723078;

// src: reasoned name (passes the float at offset 0x48 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143723060 and DAT_143723078, on to CombatAIFormulas_Interpolate_3).
float CombatAIFormulas_CalcDodgeChance(void* object)
{
    return CombatAIFormulas_Interpolate_3(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x48), DAT_143723060, DAT_143723078);
}
}   // namespace f4m_14123f110

// @f4 0x14123f130
// CombatAIFormulas::CalcEvadeChance   combataiformulas_misc.cpp:238
namespace f4m_14123f140 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate_3(float value, float low, float high);
extern float DAT_143723198;
extern float DAT_1437231b0;

// src: reasoned name (passes the float at offset 0x4C of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143723198 and DAT_1437231b0, on to CombatAIFormulas_Interpolate_3).
float CombatAIFormulas_CalcEvadeChance(void* object)
{
    return CombatAIFormulas_Interpolate_3(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x4C), DAT_143723198, DAT_1437231b0);
}
}   // namespace f4m_14123f140

// @f4 0x14123f160
// CombatAIFormulas::CalcSearchStartWaitTime   combataiformulas_misc.cpp:250
namespace f4m_14123f170 {
float MapRangeClamped(float value, float inMin, float inMax, float outMin, float outMax);

extern const float DAT_143723ac8;
extern const float DAT_143723ae0;
extern const float DAT_143723af8;
extern const float DAT_143723b10;

struct Object_14123f170;
float CombatUtilities_CalculateDistanceSquared(Object_14123f170* object); // squared distance

struct Object_14123f170
{
    float CombatAIFormulas_CalcSearchStartWaitTime();
};

float Object_14123f170::CombatAIFormulas_CalcSearchStartWaitTime()
{
    float value = CombatUtilities_CalculateDistanceSquared(this);
    return MapRangeClamped(value, DAT_143723ac8 * DAT_143723ac8, DAT_143723ae0 * DAT_143723ae0, DAT_143723af8, DAT_143723b10);
}
}   // namespace f4m_14123f170
