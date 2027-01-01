#include "bscore/bstsingleton.h"
#include "game/interface/hud/hudmeterbase.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudplayerhealthmeter.h"
#include "shared/ai/actorvalue.h"

namespace HUDMenuUtils { float CalculatePercentRelativeToAdjustedMaximumValue(const ActorValueInfo &arInfo); }
namespace UIUtils { float GetPlayerHPGain(); }

namespace HUDMenuUtils {

bool ShouldShowHealthBar() {
    return CalculatePercentRelativeToAdjustedMaximumValue(ActorValue::QHEALTH()) < 100.0f;
}

}  // namespace HUDMenuUtils

HUDPlayerHealthMeter::HUDPlayerHealthMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDActorValueMeterBase(ActorValue::QHEALTH(), arFlashObject, apMemberName, nsHUDModes::QHealthMeterModesA()),
      RadsBar_mc(GetMember("RadsBar_mc")) {
    SetLabel("$HP", false);
    eHUDMeterType = HEALTH;
    RadsBar_mc.SetMemberFloat("Percent", 0.0f);
    ShaderFXObjectsA.Add(&RadsBar_mc);
}

void HUDPlayerHealthMeter::UpdateDisplayObject() {
    UpdateRadsBar();
    HUDMeter::UpdateDisplayObject();
}

void HUDPlayerHealthMeter::SetPercent(bool abForce) {
    float gain = UIUtils::GetPlayerHPGain() * 100.0f;
    if (gain > 100.0f) {
        gain = 100.0f;
    } else if (gain < 0.0f)
        gain = 0.0f;
    bool bshowHealthBar = abForce;
    bool bResult = !bshowHealthBar && gain <= 0.0f;
    if (bResult) {
        if (HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(ActorValue::QHEALTH()) < 100.0f)
            bshowHealthBar = true;
    } else {
        bshowHealthBar = true;
    }
    HUDMeter::SetPercent(bshowHealthBar);
    if (bshowHealthBar) {
        gain += fOldPercent;
        SetBackgroundPercent(gain > 100.0f ? 100.0f : gain);
    }
}
