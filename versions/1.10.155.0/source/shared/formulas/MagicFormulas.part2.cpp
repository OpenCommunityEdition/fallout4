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
