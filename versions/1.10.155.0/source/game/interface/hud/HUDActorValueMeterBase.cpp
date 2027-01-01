#include "bscore/bscoremessage.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"
#include "game/interface/hud/hudmodes.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"

namespace HUDMenuUtils { float CalculatePercentRelativeToAdjustedMaximumValue(const ActorValueInfo &); }
namespace UIUtils { void PlayMenuSound(const char *); }

HUDActorValueMeterBase::HUDActorValueMeterBase(const ActorValueInfo &arInfo, const Scaleform::GFx::Value &arFlashObject,
                                               const char *apMemberName, const HUDModeInitParams &arInitParams)
    : HUDMeter(arFlashObject, apMemberName, arInitParams), MeterBarInternal_mc(BarMC.GetMember("MeterBarInternal_mc")), pActorValue(&arInfo),
      MeterBarFlashing(false) {
    AddFunction(mustDeref(this), &HUDActorValueMeterBase::onBarFlashedDark, BSFixedStringCS("onBarFlashedDark"), MeterBarInternal_mc);
    AddFunction(mustDeref(this), &HUDActorValueMeterBase::onBarFlashedBright, BSFixedStringCS("onBarFlashedBright"), MeterBarInternal_mc);
    AddFunction(mustDeref(this), &HUDActorValueMeterBase::onBarFlashingDone, BSFixedStringCS("onBarFlashingDone"), MeterBarInternal_mc);
}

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
