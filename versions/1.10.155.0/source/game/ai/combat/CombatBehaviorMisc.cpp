#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviormisc.local.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

CombatBehaviorDisableAim::~CombatBehaviorDisableAim() {}

void CombatBehaviorDisableAim::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
}

bool CombatPathingGoalPolicyReturnToCombatArea::GetGoalLocation(NiPoint3 &arLocation) {
    arLocation = GoalLocation;
    return true;
}

CombatBehaviorFindValidLocation::~CombatBehaviorFindValidLocation() {}

bool CombatPathingGoalPolicyFindValidLocation::GetGoalLocation(NiPoint3 &arLocation) const {
    arLocation = GoalLocation;
    return true;
}

void CombatBehaviorFindValidLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}
