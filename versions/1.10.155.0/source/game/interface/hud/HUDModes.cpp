#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudmodes.h"

HUDModes::HUDModes() : ePowerArmorHUDVisibilityRule(PAHVR_IGNORES_PA_HUD_VISIBILITY), bCanBeVisible(false) {}

bool ContainsHUDMode(const BSTArray<HUDModeType> &arModesA, const HUDModeType &arMode) {
    int index = -1;
    for (unsigned int i = 0; i < arModesA.QSize() && index == -1; ++i) {
        if (operator==((&arModesA.GetFirst())[i].QModeString(), arMode.QModeString()))
            index = i;
    }
    return index != -1;
}
