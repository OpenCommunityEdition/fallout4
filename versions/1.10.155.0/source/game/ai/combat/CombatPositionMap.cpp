#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpositionmap.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;

SettingT<INISettingCollection> bDebugCombatPositionReservations("bDebugCombatPositionReservations:Combat", false);

namespace {

AutoRegisterCombatObject<CombatPositionTracker> registerCombatPositionTracker;

}  // namespace

bool CombatPosition::CheckOverlap(const CombatPosition &arPosition) const {
    return CombatUtilities::CheckDistance(Location, arPosition.Location) < fRadius + arPosition.fRadius;
}

void CombatPosition::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&Location, sizeof(Location), 0);
    apSaveGameBuffer->SaveData(&fRadius, sizeof(fRadius), 0);
}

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

void CombatPositionTracker::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hActor, 0);
}
