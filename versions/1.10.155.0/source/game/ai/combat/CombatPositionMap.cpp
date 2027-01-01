#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatpositionmap.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;

SettingT<INISettingCollection> bDebugCombatPositionReservations("bDebugCombatPositionReservations:Combat", false);

float CombatPositionMap::CalculatePositionRadius(float apActor) const {
    return fCombatPositionRadiusBuffer.Float() + apActor;
}

void CombatPositionTracker::ProcessEvent(const CombatMovementEvent &arEvent) {
    CombatPositionMap::QInstance().ReservePosition(arEvent.QActor(), arEvent.QLocation(), CombatPositionMap::PRIMARY);
}
