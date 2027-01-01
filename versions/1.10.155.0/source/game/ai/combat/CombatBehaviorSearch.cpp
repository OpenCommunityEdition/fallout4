#include "bsmain/setting.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorsearch.h"
#include "game/ai/combat/combatbehaviorsearch.local.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatSearchLocationLOSGoalHeuristic;

void CombatBehaviorContextSearch::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}

void CombatPathingGoalPolicySearch::AddIgnoreLocation(const NiPoint3 &arLocation) {
    IgnoreLocationArray.Add(arLocation);
}

void CombatBehaviorSearchWander::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

float CombatPathingGoalPolicyInvestigateLocation::GetGoalHeuristic(const CombatNavmeshSearchNode &arNode) const {
    if (arNode.QUserData() == 0xFFFF)
        return fCombatSearchLocationLOSGoalHeuristic.Float();
    return CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
}

void CombatBehaviorSearchCenter::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorSearchInvestigateFromCover::Exit() {
    CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->ClearStance();
}
