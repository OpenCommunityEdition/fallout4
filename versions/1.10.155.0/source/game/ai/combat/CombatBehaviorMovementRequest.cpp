#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/combat/combatbehaviormovementrequest.local.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

CombatBehaviorTreeMovementRequest::CombatBehaviorTreeMovementRequest() : CombatBehaviorTree("MovementRequest") {}

void CombatBehaviorContextMovementRequest::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,
        CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spRequest);
}

void CombatBehaviorContextMovementRequest::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
    CombatSharedObject *pLoad = CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spRequest = static_cast<CombatMovementRequest *>(pLoad);
}

void CombatBehaviorMovementRequest::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spRequest);
}

void CombatBehaviorMovementRequest::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatSharedObject *pLoad = CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spRequest = static_cast<CombatMovementRequest *>(pLoad);
    if (!spRequest)
        CombatBehaviorController::QCurrentThread()->Abort();
}

void CombatMovementRequest::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);
}

void CombatMovementRequest::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    Flags.LoadGame(apLoadGameBuffer);
}
