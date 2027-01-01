#include "game/interface/hud/hudrollover.h"

void HUDRollover::SetActivateButtonEnabled(bool aEnabled) {
    ActivateButton.SetButtonDisabled(!aEnabled);
}

void HUDRollover::HideActivateButton() {
    ActivateButton.SetButtonVisible(false);
}

void HUDRollover::SetSecondaryButtonEnabled(bool aEnabled) {
    SecondaryButton.SetButtonDisabled(!aEnabled);
}

void HUDRollover::HideSecondaryButton() {
    SecondaryButton.SetButtonVisible(false);
}
