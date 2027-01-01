#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"

namespace HUDMenuUtils { float CalculatePercentRelativeToAdjustedMaximumValue(const ActorValueInfo &); }
namespace UIUtils { void PlayMenuSound(const char *); }

float HUDActorValueMeterBase::CalculatePercent() {
    return HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(*GetValueInfo());
}

void HUDActorValueMeterBase::BeginFlashingMeterBar() {
    if (CanPlaySoundEffects() && BarFlashStartSound.QLength() != 0)
        UIUtils::PlayMenuSound(BarFlashStartSound.QString());
    if (!MeterBarFlashing)
        MeterBarInternal_mc.GotoAndPlay("Start");
    OnBeginFlashingMeter();
}

void HUDActorValueMeterBase::OnBeginFlashingMeter() {
    MeterBarFlashing = true;
}

void HUDActorValueMeterBase::OnFinishedFlashingMeter() {
    MeterBarFlashing = false;
}

bool HUDActorValueMeterBase::CanPlaySoundEffects() const {
    return CanBeVisible();
}

void HUDActorValueMeterBase::onBarFlashedDark(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    if (CanPlaySoundEffects() && BarFlashedDarkSound.QLength() != 0)
        UIUtils::PlayMenuSound(BarFlashedDarkSound.QString());
}

void HUDActorValueMeterBase::onBarFlashedBright(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    if (CanPlaySoundEffects() && BarFlashedBrightSound.QLength() != 0)
        UIUtils::PlayMenuSound(BarFlashedBrightSound.QString());
}

void HUDActorValueMeterBase::onBarFlashingDone(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    OnFinishedFlashingMeter();
}

const ActorValueInfo *HUDActorValueMeterBase::GetValueInfo() const {
    return pActorValue;
}
