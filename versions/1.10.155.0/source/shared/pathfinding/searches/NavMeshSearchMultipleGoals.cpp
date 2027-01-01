#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "shared/pathfinding/searches/navmeshsearchmultiplegoals.h"

NavMeshSearchMultipleGoals::NavMeshSearchMultipleGoals() : iFirstGoalNodeFound(0xFFFFFFFF) {}

NavMeshSearchMultipleGoals::~NavMeshSearchMultipleGoals() {}

bool NavMeshSearchMultipleGoals::IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *apNode) {
    bool bfound = false;
    for (unsigned int i = 0; i < GoalNodeKeys.QSize(); ++i) {
        if (bfound)
            break;
        if (apNode->QKey() == (&GoalNodeKeys.GetFirst())[i]) {
            iFirstGoalNodeFound = i;
            bfound = true;
        }
    }
    return bfound;
}
