#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviortreenode.h"

bool CombatBehaviorNode::Validate(const CombatBehaviorTreeNode *apNode) {
    return apNode->QChildCount() > 0;
}

bool CombatBehaviorBranch::Validate(const CombatBehaviorTreeNode *apNode) {
    return apNode->QChildCount() == 1;
}

bool CombatBehaviorAction::Validate(const CombatBehaviorTreeNode *apNode) {
    return apNode->QChildCount() == 0;
}
