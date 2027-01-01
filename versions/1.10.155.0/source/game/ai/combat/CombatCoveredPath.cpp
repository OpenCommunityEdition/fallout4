#include "game/ai/combat/combatcoveredpath.local.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void CombatPathingGoalPolicyCovered::FinishSearch(CombatNavmeshSearch *apCombatNavmeshSearch) {}

CombatPathingSearchPolicyCovered::CombatPathingSearchPolicyCovered() {
    pSearch = 0;
    pRequest = 0;
    bCanFloat = false;
    Start = NiPoint3::ZERO;
    fDirection = 0.0f;
}
