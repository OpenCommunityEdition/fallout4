#include "f4_common.h"
#include <float.h>
#include "Actor.h"
#include "AITimer.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141193f20
// CombatRange::ClampDistance   combatdefs.h:119
namespace f4m_141193f30 {
// Reasoned: a range (min at 0x00, max at 0x04); clamps a value into it.
struct FUN_141193f30_Range
{
    float CombatRange_ClampDistance(float value) const;

    float minimum; // 0x00
    float maximum; // 0x04
};

float FUN_141193f30_Range::CombatRange_ClampDistance(float value) const
{
    float lo = minimum;
    if (value > maximum)
        return maximum;
    if (value < lo)
        return lo;
    return value;
}
}   // namespace f4m_141193f30
