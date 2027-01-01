#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatbehaviortreemanager.local.h"
#include "game/ai/combat/combatbehaviortreenode.h"

#undef BS_FILE
#define BS_FILE "AI\\Combat\\CombatBehaviorTreeManager.cpp"

CombatBehaviorTreeNode *CombatBehaviorTreeManager::FindRootNode(const BSFixedString &arRootID) const {
    const CombatBehaviorTree *pRoot = FindRoot(arRootID);
    if (pRoot)
        return pRoot->QRoot();
    return 0;
}

void CombatBehaviorTreeManager::Init() {
    AutoMemContext memContext(MC_AI_COMBAT, true, BS_FILE, 74);
    InitializeTrees();
    ValidateTrees();
}

CombatBehaviorTreeCombat::CombatBehaviorTreeCombat() : CombatBehaviorTree("Combat") {}

void CombatBehaviorTreeCombat::Initialize() {
    CreateTree(
        AddNode("Combat Parallel", CreateObject<CombatBehaviorParallel>())[
            AddNode("Movement Link", CreateLink("Movement")),
            AddNode("Action Link", CreateLink("Action"))
        ]);
}

CombatBehaviorTreeCombat CombatTree;
