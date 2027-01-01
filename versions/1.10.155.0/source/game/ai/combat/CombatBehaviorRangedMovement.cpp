#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorrangedmovement.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

void CombatBehaviorContextRangedMovement::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}

void CombatBehaviorStrafe::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorCrouch::Update() {
    if (AITimer::QTimer() - CrouchTimer.QStartTime() >= CrouchTimer.QTargetTime())
        CombatBehaviorController::QCurrentThread()->Ascend();
}

void CombatBehaviorCrouch::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CrouchTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorCrouch::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CrouchTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorCheckRangedTarget::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorCheckRangedTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    UpdateTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorAdjustRange::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}
