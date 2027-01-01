#include "f4_common.h"
#include <math.h>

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
