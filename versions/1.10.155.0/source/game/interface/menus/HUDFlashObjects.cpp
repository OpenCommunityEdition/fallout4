#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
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

FlashLocationText::FlashLocationText(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName) :
                                     HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QLocationTextModesA()) {
    SetMemberString("autoSize", "left");
    SetText(" ");
}

void FlashExplosiveIndicators::SingleExplosiveIndicator::OnExplosiveIndicatorInactive() {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(*this);
    kGFxDisplayObjectScopedUpdate.SetVisible(false);
}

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
