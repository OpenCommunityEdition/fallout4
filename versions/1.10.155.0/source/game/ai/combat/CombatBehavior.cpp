#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviortreenode.h"

bool CombatBehaviorNode::Validate(const CombatBehaviorTreeNode *apNode) {
    if (apNode->QChildCount() == 0)
        BSWARNING(WARN_COMBAT, "Behavior node '%s' needs to have at least one child", apNode->GetDisplayName());
    return apNode->QChildCount() > 0;
}

bool CombatBehaviorBranch::Validate(const CombatBehaviorTreeNode *apNode) {
    if (apNode->QChildCount() != 1)
        BSWARNING(WARN_COMBAT, "Behavior node '%s' has %u children, but can have only one", apNode->GetDisplayName(),
            apNode->QChildCount());
    return apNode->QChildCount() == 1;
}

bool CombatBehaviorAction::Validate(const CombatBehaviorTreeNode *apNode) {
    if (apNode->QChildCount() != 0)
        BSWARNING(WARN_COMBAT, "Action node '%s' has %u children, but should have none", apNode->GetDisplayName(), apNode->QChildCount());
    return apNode->QChildCount() == 0;
}
