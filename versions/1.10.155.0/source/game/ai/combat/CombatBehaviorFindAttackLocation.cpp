#include "bsmain/setting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorfindattacklocation.h"
#include "game/ai/combat/combatbehaviorfindattacklocation.local.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty;

CombatBehaviorTreeFindAttackLocation::CombatBehaviorTreeFindAttackLocation() : CombatBehaviorTree("FindAttackLocation") {}

void CombatBehaviorFindLateralAttackLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CheckLOSTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorFindLateralAttackLocation::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatAimController *>(pLoad2);
    CheckLOSTimer.LoadGame(apLoadGameBuffer);
}

float CombatPathingGoalPolicyFindAttackLocation::GetGoalHeuristic(const CombatNavmeshSearchNode &arCombatNavmeshSearchNode) const {
    if (pSearch->QLastAStarNodeSearched()->QHeuristic() > 0.0f)
        return pSearch->QLastAStarNodeSearched()->QHeuristic() * fCombatFindAttackLocationGoalHeuristicOutsideRangeMult.Float() + fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty.Float();
    return 0.0f;
}

void CombatPathingGoalPolicyFindAttackLocation::operator=(const CombatPathingGoalPolicyFindAttackLocation &arPolicy) {
    pSearch = arPolicy.pSearch;
    spAimController = arPolicy.spAimController;
    OptimalRange = arPolicy.OptimalRange;
    MaximumRange = arPolicy.MaximumRange;
}

void CombatPathingGoalPolicyFindAttackLocation::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    OptimalRange.SaveGame(apSaveGameBuffer);
    MaximumRange.SaveGame(apSaveGameBuffer);
}

void CombatPathingGoalPolicyFindAttackLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatAimController *>(pLoad);
    OptimalRange.LoadGame(apLoadGameBuffer);
    MaximumRange.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorFindAttackLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CheckLOSTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorFindAttackLocation::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatAimController *>(pLoad2);
    CheckLOSTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorFindAllyAttackLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CheckLOSTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorFindAllyAttackLocation::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CheckLOSTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorFindHoldPositionAttackLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CheckLOSTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorFindHoldPositionAttackLocation::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    CheckLOSTimer.LoadGame(apLoadGameBuffer);
}
