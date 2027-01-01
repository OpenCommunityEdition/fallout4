#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudcriticalmeter.h"
#include "game/interface/hud/hudmeterbase.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

extern NiPointer<PlayerCharacter> pPlayer;

float HUDCriticalMeter::CalculatePercent() {
    return pPlayer->QVATSCriticalCharge();
}

void HUDCriticalMeter::SetForceVisible(bool abForceVisible) {
    bForceVisible = abForceVisible;
    if (!abForceVisible)
        DisableWidgetDisplay();
}
