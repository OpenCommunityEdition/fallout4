#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmodes.h"
#include "scaleform/gfx/gfx_player.h"

extern SettingT<INISettingCollection> fDefaultFadePerSecond;

SettingT<INISettingCollection> fDefaultFadePerSecond("fDefaultFadePerSecond:Interface", 1000.0f);

HUDComponentBase::HUDComponentBase(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName,
                                   const HUDModeInitParams &arInitParams) : BSGFxShaderFXTarget(arFlashObject, apMemberName),
                                   ValidHUDModes(arInitParams), fFadePerSecond(fDefaultFadePerSecond.Float()), eFadeState(FS_IN),
                                   bFlashElementsRegistered(true), bWidgetDisplayEnabled(false), DisplayWarningColor(false) {}

bool HUDComponentBase::IsValidHUDMode() const {
    return ValidHUDModes.QCanBeVisible();
}

void HUDComponentBase::SetDisplayWarningColor(bool aDisplayWarningColor) {
    if (DisplayWarningColor != aDisplayWarningColor) {
        DisplayWarningColor = aDisplayWarningColor;
        SetColor();
    }
}

void HUDComponentBase::UpdateHUDMode(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arModesA) {
    ValidHUDModes.OnHUDModesChanged(arModesA);
    bool bCanBeVisible = CanBeVisible();
    BSGFxDisplayObjectScopedUpdate(*this).SetAlpha(bCanBeVisible ? 100.0f : 0);
    eFadeState = static_cast<HUDComponentBase::FADE_STATE>(!bCanBeVisible);
}

void HUDComponentBase::SetColor() {
    SetToHUDColor(DisplayWarningColor);
}

void HUDComponentBase::OnRegisterFlashElements() {
    bFlashElementsRegistered = true;
}

void HUDComponentBase::EnableWidgetDisplay() {
    bWidgetDisplayEnabled = true;
    FadeOutTimer.DeactivateTimer();
}

void HUDComponentBase::DisableWidgetDisplay() {
    bWidgetDisplayEnabled = false;
    FadeOutTimer.DeactivateTimer();
}
