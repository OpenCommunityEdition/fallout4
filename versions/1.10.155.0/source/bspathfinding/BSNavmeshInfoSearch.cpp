#include "bsmain/xinisetting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfosearch.h"
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);
SettingT<INISettingCollection> fMinimalUsePathingCostSC("fMinimalUsePathingCost:Pathfinding", 409600.0f);

BSNavmeshInfoSearch::BSNavmeshInfoSearch() {
    pStartMesh = 0;
    pGoalMesh = 0;
    pActorLockData = 0;
    bSameSpace = false;
    bReverseDoorLockCheck = false;
    bRestrictToLoadedArea = false;
}

BSNavmeshInfoSearch::~BSNavmeshInfoSearch() {}

bool BSNavmeshInfoSearch::IsGoalNode(const AStarNode<const BSNavmeshInfo *,
                                     BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > *apNode) {
    return apNode->QNodeData() == pGoalMesh;
}

BSPrecomputedNavmeshInfoSearch::~BSPrecomputedNavmeshInfoSearch() {}
