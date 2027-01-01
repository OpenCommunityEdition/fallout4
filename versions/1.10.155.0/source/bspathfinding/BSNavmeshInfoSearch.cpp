#include "bsmain/xinisetting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfosearch.h"
#include "bspathfinding/bspathingdoor.h"
#include "bssystem/bstsmartpointer.h"

SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);
SettingT<INISettingCollection> fMinimalUsePathingCostSC("fMinimalUsePathingCost:Pathfinding", 409600.0f);

BSNavmeshInfoSearch::~BSNavmeshInfoSearch() {}

bool BSNavmeshInfoSearch::IsGoalNode(const AStarNode<const BSNavmeshInfo *,
                                     BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > *apNode) {
    return apNode->QNodeData() == pGoalMesh;
}

BSPrecomputedNavmeshInfoSearch::~BSPrecomputedNavmeshInfoSearch() {}
