#include "bscore/bstsingleton.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatbehaviortreenode.h"

CombatBehaviorTree::CombatBehaviorTree(const char *apName) : Name(apName), pRoot(0) {
    BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().RegisterBehaviorTree(this);
}

CombatBehaviorTree::~CombatBehaviorTree() {
    delete pRoot;
}

bool CombatBehaviorTree::ValidateTree() const {
    return true;
}
