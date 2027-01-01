#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/hudflashobjects.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"

namespace HUDCRC32 { extern BSFixedString HDT_SHOW_HIT_MARKER; }
namespace nsHUDModes { const HUDModeInitParams &QStealthMeterModesA(); }
namespace nsHUDModes { const HUDModeInitParams &QLocationTextModesA(); }
namespace HUDNamespace { extern SettingT<INISettingCollection> iMaxExplosiveIndicators; }
namespace HUDNamespace { extern SettingT<INISettingCollection> iMaxDirectionalHitIndicators; }

SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
SettingT<INISettingCollection> fExplosiveIndicatorScreenRadius("fExplosiveIndicatorScreenRadius:Interface", 133.2f);

namespace HUDNamespace {

SettingT<INISettingCollection> iMaxExplosiveIndicators("iMaxExplosiveIndicators:Interface", 8);
SettingT<INISettingCollection> iMaxDirectionalHitIndicators("iMaxDirectionalHitIndicators:Interface", 16);

}  // namespace HUDNamespace

bool FlashHitIndicator::ProcessHUDMessage(const HUDDataBase &arData) {
    if (arData.QType() == HUDCRC32::HDT_SHOW_HIT_MARKER) {
        EnableWidgetDisplay();
        GotoAndPlay("Start");
        return true;
    }
    return false;
}

void FlashHitIndicator::ShowHitIndicator() {
    EnableWidgetDisplay();
    GotoAndPlay("Start");
}

void FlashHitIndicator::onAnimationComplete(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    DisableWidgetDisplay();
}

FlashStealth::FlashStealth(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName) : HUDComponentBase(arFlashObject,
                           apMemberName, nsHUDModes::QStealthMeterModesA()) {
    DisableWidgetDisplay();
}

void FlashStealth::SetStealthMeterValues(const char *apSneakText, float afPercent, bool abForceValue, bool abInWarningMode) {
    SetDisplayWarningColor(abInWarningMode);
    SetColor();
    Scaleform::GFx::Value args[3];
    args[0].SetString(apSneakText);
    if (afPercent > 100.0f) {
        afPercent = 100.0f;
    } else if (afPercent < 0.0f)
        afPercent = 0.0f;
    args[1].SetNumber(afPercent * 0.7f);
    args[2].SetBoolean(abForceValue);
    Invoke("SetStealthMeter", 0, args, 3);
}

FlashLocationText::FlashLocationText(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName) :
                                     HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QLocationTextModesA()) {
    SetMemberString("autoSize", "left");
    SetText(" ");
}

FlashExplosiveIndicators::FlashExplosiveIndicators(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QExplosiveIndicatorsModesA()),
      ExplosiveIndicatorsA(HUDNamespace::iMaxExplosiveIndicators.UInt()) {
    EnableWidgetDisplay();
    SetDisplayWarningColor(true);

    BSGFxDisplayObject::DisplayObjectInit SubObjectsInit;
    SubObjectsInit.symbolName << "ExplosiveIndicator";
    SubObjectsInit.initDisplayInfo.SetAlpha(100.0);
    SubObjectsInit.initDisplayInfo.SetVisible(false);
    SubObjectsInit.initDisplayInfo.SetRotation(0.0);
    SubObjectsInit.initDisplayInfo.SetX(0.0);
    SubObjectsInit.initDisplayInfo.SetY(0.0);

    for (unsigned int uiindex = 0; uiindex < HUDNamespace::iMaxExplosiveIndicators.UInt(); ++uiindex) {
        AddChild(ExplosiveIndicatorsA, SubObjectsInit);
        ShaderFXObjectsA.Add(ExplosiveIndicatorsA.GetLast().get());
    }
}

void FlashExplosiveIndicators::SingleExplosiveIndicator::OnExplosiveIndicatorInactive() {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(*this);
    kGFxDisplayObjectScopedUpdate.SetVisible(false);
}

FlashDirectionalHitIndicators::FlashDirectionalHitIndicators(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QDirectionalHitIndicatorsModesA()),
      DirectionalHitIndicatorsA(HUDNamespace::iMaxDirectionalHitIndicators.UInt()) {
    EnableWidgetDisplay();
    SetDisplayWarningColor(true);

    BSGFxDisplayObject::DisplayObjectInit SubObjectsInit;
    SubObjectsInit.symbolName << "DirectionalHitIndicator";
    SubObjectsInit.initDisplayInfo.SetAlpha(100.0);
    SubObjectsInit.initDisplayInfo.SetVisible(false);
    SubObjectsInit.initDisplayInfo.SetRotation(0.0);
    SubObjectsInit.initDisplayInfo.SetX(0.0);
    SubObjectsInit.initDisplayInfo.SetY(0.0);

    for (unsigned int uiindex = 0; uiindex < HUDNamespace::iMaxDirectionalHitIndicators.UInt(); ++uiindex) {
        AddChild(DirectionalHitIndicatorsA, SubObjectsInit);
        ShaderFXObjectsA.Add(DirectionalHitIndicatorsA.GetLast().get());
    }
}

FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::SingleDirectionalHitIndicator(
    BSGFxDisplayObject &arParentObject, const BSGFxDisplayObject::DisplayObjectInit &arObjectInit)
    : BSGFxShaderFXTarget(arParentObject, arObjectInit), Arc_mc(GetMember("Arc_mc")) {}

void FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::OnDirectionalHitIndicatorActive(float afTheta, bool aIsNew) {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(*this);
    kGFxDisplayObjectScopedUpdate.SetVisible(true);
    kGFxDisplayObjectScopedUpdate.SetRotation(afTheta);
    if (aIsNew)
        Arc_mc.GotoAndPlayI(0);
}

void FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::OnDirectionalHitIndicatorInactive() {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(*this);
    kGFxDisplayObjectScopedUpdate.SetVisible(false);
}
