#include "bscore/bstevent.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudactionpointmeter.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudmenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"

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

BSEventNotifyControl HUDActionPointMeter::ProcessEvent(const MeleeAttackJustReleasedEvent &arMeleeAttackJustReleasedEvent,
                                                       BSTEventSource<MeleeAttackJustReleasedEvent> *apTEventSource) {
    SuppressLowAPSoundEffect = false;
    return Continue;
}

const ActorValueInfo *HUDActionPointMeter::GetValueInfo() const {
    return &pPlayer->GetActionCostActorValue();
}
