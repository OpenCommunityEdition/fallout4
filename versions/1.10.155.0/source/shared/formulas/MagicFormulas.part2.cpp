#include "f4_common.h"
#include <math.h>
#include "Setting.h"

// @f4 0x140665f10
// MagicFormulas::CalcWortcraftMagnitude   magicformulas.cpp:405
namespace f4m_140665f20 {
extern SettingT<GameSettingCollection> fWortcraftStrCostDenom;

class MagicFormulas {
public:
    static int CalcWortcraftMagnitude(float magnitude, int skill);
};

// src: PC_PDB_2019 0x140665f20
int MagicFormulas::CalcWortcraftMagnitude(float magnitude, int skill)
{
    const float strengthCost = fWortcraftStrCostDenom.uValue.f;
    const float scale = strengthCost > 0.0f ? strengthCost : 1.0f;
    const float divisor = static_cast<float>(skill) / scale;
    return static_cast<int>(magnitude / (divisor != 0.0f ? divisor : 1.0f));
}
}   // namespace f4m_140665f20

// @f4 0x140665f70
// MagicFormulas::CalcConstantEffectMagnitude   magicformulas.cpp:427
namespace f4m_140665f80 {
extern float DAT_14372dad8;
extern float DAT_142c4b1a0;
extern float DAT_142c48d60;

float MagicFormulas_CalcConstantEffectMagnitude(float a, float b)
{
    float v = a * b;
    v = v + DAT_14372dad8;
    v = v + DAT_142c4b1a0;
    int truncated = (int)v;
    float result = (float)truncated;
    float frac = v - result;
    if (frac < 0.0f)
        result = result - DAT_142c48d60;
    return result;
}
}   // namespace f4m_140665f80
