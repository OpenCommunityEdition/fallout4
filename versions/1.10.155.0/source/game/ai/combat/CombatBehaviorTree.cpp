#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehaviortree.local.h"
#endif

CombatBehaviorTree::CombatBehaviorTree(const char *apName) : Name(apName), pRoot(0) {
    BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().RegisterBehaviorTree(this);
}

CombatBehaviorTree::~CombatBehaviorTree() {
    delete pRoot;
}

CombatBehaviorTreeNode *CombatBehaviorTree::CreateLink(const char *apLinkName) {
    return new CombatBehaviorTreeLinkNode(BSFixedString(apLinkName));
}

#ifdef BETAVERSION
ValidateTreeFunctor::ValidateTreeFunctor(const CombatBehaviorTree *apTree) : pTree(apTree), bError(false) {}

bool ValidateTreeFunctor::QError() {
    return bError;
}
#endif

bool CombatBehaviorTree::ValidateTree() const {
    return true;
}
