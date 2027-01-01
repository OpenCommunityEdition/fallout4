#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatbehaviortreenode.h"

CombatBehaviorTree::CombatBehaviorTree(const char *apName) : Name(apName), pRoot(0) {
    BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().RegisterBehaviorTree(this);
}

CombatBehaviorTree::~CombatBehaviorTree() {
    delete pRoot;
}

CombatBehaviorTreeNode *CombatBehaviorTree::CreateLink(const char *apLinkName) {
    return new CombatBehaviorTreeLinkNode(BSFixedString(apLinkName));
}

bool CombatBehaviorTree::ValidateTree() const {
    return true;
}
