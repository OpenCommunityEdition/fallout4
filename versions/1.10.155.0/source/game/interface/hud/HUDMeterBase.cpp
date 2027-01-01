#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bsmain/setting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmeterbase.h"
#include "game/interface/hud/hudmodes.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> iHUDElementDisplayTime;
#undef BS_FILE
#define BS_FILE "Interface\\HUD\\HUDMeterBase.cpp"

HUDMeterBase::HUDMeterBase(const Scaleform::GFx::Value &arFlashObject, const char *apMemberPath, const HUDModeInitParams &arHUDModeParams)
    : HUDComponentBase(arFlashObject, apMemberPath, arHUDModeParams), DisplayText(GetMember("DisplayText_tf")), BarMC(GetMember("MeterBar_mc")),
      BracketMC(GetMember("Bracket_mc")), OptionalBarMC(AcquireOptionalMember<BSGFxShaderFXTarget>("Optional_mc")) {
    BSASSERT(36, BarMC.HasMember("Percent"), "BarMC.HasMember(\"Percent\")");

    ShaderFXObjectsA.Add(&DisplayText);
    ShaderFXObjectsA.Add(&BarMC);
    ShaderFXObjectsA.Add(&BracketMC);
    if (OptionalBarMC) {
        BSASSERT(43, mustDeref(OptionalBarMC).HasMember("Percent"), "mustDeref(OptionalBarMC).HasMember(\"Percent\")");
        ShaderFXObjectsA.Add(OptionalBarMC.get());
    }
}

void HUDMeterBase::SetMeterPercent(float afPercent) {
    BarMC.SetMemberFloat("Percent", afPercent * 0.01f);
}

void HUDMeterBase::SetBackgroundPercent(float afPercent) {
    if (OptionalBarMC)
        OptionalBarMC->SetMemberFloat("Percent", afPercent * 0.01f);
}

void HUDMeterBase::SetMeterFlashing(bool abFlashing) {
    if (abFlashing)
        BarMC.GotoAndPlay("Flashing");
    else
        BarMC.GotoAndStopI(1);
}

HUDMeter::HUDMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName, const HUDModeInitParams &arInitParams) :
                   HUDMeterBase(arFlashObject, apMemberName, arInitParams), fOldPercent(100.0f) {
    int iInt = iHUDElementDisplayTime.Int();
    bForceVisible = false;
    uiDisplayTime = iInt;
}

void HUDMeter::SetPercent(bool abForce) {
    float fCalculatePercent = CalculatePercent();
    if (fCalculatePercent != fOldPercent || abForce) {
        fOldPercent = fCalculatePercent;
        BarMC.SetMemberFloat("Percent", fCalculatePercent * 0.01f);
        EnableWidgetDisplayMS(uiDisplayTime);
    }
}

float HUDMeter::CalculatePercent() {
    return 100.0f;
}

void HUDMeter::UpdateDisplayObject() {
    SetPercent(bForceVisible);
    HUDComponentBase::UpdateDisplayObject();
}
