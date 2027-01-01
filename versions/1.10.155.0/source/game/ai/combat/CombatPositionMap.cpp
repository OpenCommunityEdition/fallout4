#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpositionmap.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;

SettingT<INISettingCollection> bDebugCombatPositionReservations("bDebugCombatPositionReservations:Combat", false);

namespace {

AutoRegisterCombatObject<CombatPositionTracker> registerCombatPositionTracker;

}  // namespace

void CombatPosition::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 12, 4);
    apLoadGameBuffer->LoadDataEndian(&fRadius, 4, 4);
}

CombatPositionMap::~CombatPositionMap() {}

void CombatPositionMap::UnreservePosition(Actor *apActor, CombatPositionMap::POSITION aePosition) {
    UnreservePosition(apActor->GetActorHandle(), aePosition);
}

float CombatPositionMap::CalculateLOFRadius(Actor *apActor) const {
    return apActor->GetWidth() * 0.5f;
}

float CombatPositionMap::CalculatePositionRadius(Actor *apActor) const {
    float fValue = apActor->GetRadius();
    return fCombatPositionRadiusBuffer.uValue.f + fValue;
}

float CombatPositionMap::CalculatePositionRadius(float apActor) const {
    return fCombatPositionRadiusBuffer.Float() + apActor;
}

bool CombatPositionMap::CheckReservedActorValid(Actor *apActor, Actor *apReservedActor) const {
    return apReservedActor && apReservedActor != apActor && !apActor->IsInCombatWithActor(apReservedActor);
}

void CombatPositionTracker::ProcessEvent(const CombatMovementEvent &arEvent) {
    CombatPositionMap::QInstance().ReservePosition(arEvent.QActor(), arEvent.QLocation(), CombatPositionMap::PRIMARY);
}
