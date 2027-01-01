#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudrollover.h"
#include "scaleform/gfx/gfx_player.h"

namespace UIUtils { void SetText(Scaleform::GFx::Value &, const char *, bool, bool); }

HUDRollover::HUDRollover(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QActivatePromptModesA()), RolloverName_tf(GetMember("RolloverName_tf")),
      ButtonHintbar_mc(GetMember("ButtonHintBar_mc")), LegendaryIcon_mc(GetMember("LegendaryIcon_mc")),
      TaggedForSearchIcon_mc(GetMember("TaggedForSearchIcon_mc")), ActivateButton(GetMember("ActivateButton")),
      SecondaryButton(GetMember("PlayHolotapeButton")) {
    ShaderFXObjectsA.Add(&RolloverName_tf);
    ShaderFXObjectsA.Add(&ButtonHintbar_mc);

    HideRollover();
    RefreshRolloverIconsFromMappings();
}

void HUDRollover::SetActivateButtonEnabled(bool aEnabled) {
    ActivateButton.SetButtonDisabled(!aEnabled);
}

void HUDRollover::HideActivateButton() {
    ActivateButton.SetButtonVisible(false);
}

void HUDRollover::ShowRolloverNoun(const char *apText) {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(RolloverName_tf);
    kGFxDisplayObjectScopedUpdate.SetVisible(true);
    UIUtils::SetText(RolloverName_tf.AsGFxValue(), apText, false, true);
}

void HUDRollover::HideRolloverNoun() {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(RolloverName_tf);
    kGFxDisplayObjectScopedUpdate.SetVisible(false);
}

void HUDRollover::SetLegendaryIconVisible(bool abVisible) {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(LegendaryIcon_mc);
    kGFxDisplayObjectScopedUpdate.SetVisible(abVisible);
}

void HUDRollover::SetTaggedForSearchIconVisible(bool abVisible) {
    BSGFxDisplayObjectScopedUpdate kGFxDisplayObjectScopedUpdate(TaggedForSearchIcon_mc);
    kGFxDisplayObjectScopedUpdate.SetVisible(abVisible);
}

void HUDRollover::SetSecondaryButtonEnabled(bool aEnabled) {
    SecondaryButton.SetButtonDisabled(!aEnabled);
}

void HUDRollover::HideSecondaryButton() {
    SecondaryButton.SetButtonVisible(false);
}
