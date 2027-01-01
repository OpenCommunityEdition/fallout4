#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudcriticalmeter.h"
#include "game/interface/hud/hudmeterbase.h"
#include "game/interface/hud/hudmodes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> iHUDElementDisplayTimeShort;

HUDCriticalMeter::HUDCriticalMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDMeter(arFlashObject, apMemberName, nsHUDModes::QCritMeterModesA()), CritMeterStars_mc(GetMember("CritMeterStars_mc")) {
    SetLabel("$CRIT", false);
    eHUDMeterType = CRIT;
    fOldPercent = pPlayer->QVATSCriticalCharge();
    uiDisplayTime = iHUDElementDisplayTimeShort.Int();
    ShaderFXObjectsA.Add(&CritMeterStars_mc);
}

float HUDCriticalMeter::CalculatePercent() {
    return pPlayer->QVATSCriticalCharge();
}

void HUDCriticalMeter::SetForceVisible(bool abForceVisible) {
    bForceVisible = abForceVisible;
    if (!abForceVisible)
        DisableWidgetDisplay();
}
