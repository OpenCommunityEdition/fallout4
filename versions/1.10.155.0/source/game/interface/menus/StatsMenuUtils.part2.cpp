#include "f4_common.h"
#include <math.h>

// @f4 0x140bc4b50
// nsStatsMenuUtils::ActorValueDamaged   statsmenuutils.cpp:72
namespace f4m_140bc4b60 {
// nsStatsMenuUtils_ActorValueDamaged: asks the manager at pPlayer (its interface at +0x58) for a float about the given object
// and reports whether that value is zero (within 0.0001).
// src: reasoned (name unknown)

struct Subject_140bc4b60;

struct ValueSource_140bc4b60 {
    virtual void  Unk00();
    virtual float Unk01(Subject_140bc4b60* a_subject);  // 08
};

struct Manager_140bc4b60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    ValueSource_140bc4b60 source;  // 58
};

extern Manager_140bc4b60* pPlayer;
bool nsStatsMenuUtils_ActorValueDamaged(Subject_140bc4b60* a_subject)
{
    return fabsf(pPlayer->source.Unk01(a_subject)) <= 0.0001f;
}
}   // namespace f4m_140bc4b60

// @f4 0x140bc4bf0
// nsStatsMenuUtils::CalculateRadiationDamagePercentOfLethal   statsmenuutils.cpp:85
namespace f4m_140bc4c00 {
struct Source {
    uint8_t unknown000[0x1d0];
    uint64_t unknown1d0;
};

struct Interface {
    virtual void unknown000();
    virtual float unknown008(uint64_t value);
};

struct Object {
    uint8_t unknown000[0x58];
    Interface unknown058;
};

extern Object* pPlayer;
extern float DAT_14372c510;
extern float DAT_142c48d60;

Source* BSTSingletonImplicit_QInstance();

float nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal()
{
    Object* object = pPlayer;
    float divisor = DAT_14372c510;
    Source* source = BSTSingletonImplicit_QInstance();
    float value = object->unknown058.unknown008(source->unknown1d0);
    float maxValue = DAT_142c48d60;
    float quotient = value / divisor;
    if (quotient > maxValue)
        quotient = maxValue;
    else if (quotient < 0.0f)
        quotient = 0.0f;
    return quotient;
}
}   // namespace f4m_140bc4c00
