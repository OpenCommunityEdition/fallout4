#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudactionpointmeter.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmeterbase.h"
#include "game/interface/menus/hudmenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"

namespace HUDMenuUtils { float CalculatePercentRelativeToAdjustedMaximumValue(const ActorValueInfo &arInfo); }
extern NiPointer<PlayerCharacter> pPlayer;

bool HUDActionPointMeter::CanPlaySoundEffects() const {
    return !SuppressLowAPSoundEffect && (HUDComponentBase::CanBeVisible() ||
        PowerArmorGeometry::QInstance().GetPowerArmorShouldBeVisible());
}

void HUDActionPointMeter::OnBeginFlashingMeter() {
    HUDActorValueMeterBase::OnBeginFlashingMeter();
    if (CanPlaySoundEffects())
        SuppressLowAPSoundEffect = true;
}

void HUDActionPointMeter::SetPercent(bool abForce) {
    bool shouldShowMeter = abForce || HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(ActorValue::QACTION_POINTS()) < 100.0f;
    HUDMeter::SetPercent(shouldShowMeter);
}

BSEventNotifyControl HUDActionPointMeter::ProcessEvent(const MeleeAttackJustReleasedEvent &arMeleeAttackJustReleasedEvent,
                                                       BSTEventSource<MeleeAttackJustReleasedEvent> *apTEventSource) {
    SuppressLowAPSoundEffect = false;
    return Continue;
}

const ActorValueInfo *HUDActionPointMeter::GetValueInfo() const {
    return &pPlayer->GetActionCostActorValue();
}
