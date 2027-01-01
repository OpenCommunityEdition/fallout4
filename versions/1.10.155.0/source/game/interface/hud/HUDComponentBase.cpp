#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/ai/playercharacter.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmodes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fDefaultFadePerSecond;
#undef BS_FILE
#define BS_FILE "Interface\\HUD\\HUDComponentBase.cpp"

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

bool HUDComponentBase::CanBeVisible() const {
    bool bResult = bWidgetDisplayEnabled || FadeOutTimer.QIsActiveAndCountingDown();
    if (bResult) {
        if (IsValidHUDMode() && !pPlayer->IsDead(false))
            return true;
    }
    return false;
}

void HUDComponentBase::UpdateHUDMode(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arModesA) {
    BSASSERT(67, (Type & VTC_TypeMask) == 10, "IsDisplayObject()");
    ValidHUDModes.OnHUDModesChanged(arModesA);
    bool bCanBeVisible = CanBeVisible();
    BSGFxDisplayObjectScopedUpdate(*this).SetAlpha(bCanBeVisible ? 100.0f : 0);
    eFadeState = static_cast<HUDComponentBase::FADE_STATE>(!bCanBeVisible);
}

void HUDComponentBase::SetColor() {
    BSASSERT(80, (Type & VTC_TypeMask) == 10, "IsDisplayObject()");
    SetToHUDColor(DisplayWarningColor);
}

void HUDComponentBase::OnRegisterFlashElements() {
    BSASSERT(122, !bFlashElementsRegistered, "!bFlashElementsRegistered");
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

void HUDComponentBase::EnableWidgetDisplayMS(unsigned int arMilliSecondsToDelayUntilFadeOut) {
    bWidgetDisplayEnabled = false;
    FadeOutTimer.StartCountdownMS(arMilliSecondsToDelayUntilFadeOut);
}

bool HUDComponentBase::IsWidgetDisplayEnabled() const {
    return bWidgetDisplayEnabled || FadeOutTimer.QIsActiveAndCountingDown();
}
