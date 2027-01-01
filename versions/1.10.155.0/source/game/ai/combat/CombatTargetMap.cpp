#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combattargetmap.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bDebugCombatTargetLocations("bDebugCombatTargetLocations:Combat", false);

namespace {

AutoRegisterCombatObject<CombatTargetLocation> registerCombatTargetLocation;
AutoRegisterCombatObject<CombatTargetLocationSearch> registerCombatTargetLocationSearch;
AutoRegisterCombatObject<CombatTargetLocationSearchResult> registerCombatTargetLocationSearchResult;

}  // namespace

void CombatTargetLocationSearch::GetGoalLocation(NiPoint3 &arLocation) const {
    arLocation = GoalLocationArray[uiGoalLocationIndex].Location;
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationActor> autoRegisterCombatPathingRequestFindTargetLocation;
