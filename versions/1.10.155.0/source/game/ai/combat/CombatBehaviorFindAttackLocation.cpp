#include "bsmain/setting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "game/ai/combat/combatbehaviorfindattacklocation.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty;

float CombatPathingGoalPolicyFindAttackLocation::GetGoalHeuristic(const CombatNavmeshSearchNode &arCombatNavmeshSearchNode) const {
    if (pSearch->QLastAStarNodeSearched()->QHeuristic() > 0.0f)
        return pSearch->QLastAStarNodeSearched()->QHeuristic() * fCombatFindAttackLocationGoalHeuristicOutsideRangeMult.Float() + fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty.Float();
    return 0.0f;
}
