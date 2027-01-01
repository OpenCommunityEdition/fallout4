#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x1409cbf60
// PowerArmor::HandleActionPointsModified   powerarmor.cpp:1705
namespace f4m_1409cbf70 {
extern void* TESObjectREFR_pPlayerRefr;   // the object this applies to
extern float DAT_14372c5e8;   // the push scale

void PowerArmor_DrainPlayerBattery(float push);  // applies the push

// src: reasoned name. For that object only: when moving forward and the change is negative, applies a push against it.
void PowerArmor_HandleActionPointsModified(void* object, float forward, float change)
{
    if (object == TESObjectREFR_pPlayerRefr && forward > 0.0f && change < 0.0f) {
        PowerArmor_DrainPlayerBattery(-(DAT_14372c5e8 * change));
    }
}
}   // namespace f4m_1409cbf70
