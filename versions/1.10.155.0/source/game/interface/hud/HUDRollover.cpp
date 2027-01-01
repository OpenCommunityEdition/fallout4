#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudrollover.h"
#include "scaleform/gfx/gfx_player.h"

namespace UIUtils { void SetText(Scaleform::GFx::Value &, const char *, bool, bool); }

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
