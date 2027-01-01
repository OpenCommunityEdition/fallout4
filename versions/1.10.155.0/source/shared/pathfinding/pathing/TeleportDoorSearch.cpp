#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "shared/pathfinding/pathing/teleportdoorsearch.h"
#include "shared/pathfinding/pathing/teleportpath.h"
#include "shared/tesforms/world/tesworldspace.h"

TeleportDoorSearch::TeleportDoorSearch() {
}

TeleportDoorSearch::~TeleportDoorSearch() {}

bool TeleportDoorSearch::IsGoalNode(const AStarNode<ParentSpaceNode, TeleportLink> *apNode) {
    if (Restrictions == BSPathing::TELEPORT_DOOR_PATH_FIND_FIRST_WORLDSPACE) {
        WORLD_MAP_DATA *pworlddata = apNode->QNodeData().pWorldSpace ? apNode->QNodeData().pWorldSpace->GetWorldMapData() : 0;
        if (!apNode->QNodeData().bWorldSpace || !pworlddata || !pworlddata->iUsableWidth || !pworlddata->iUsableHeight)
            return false;
    } else if (apNode->QNodeData().bWorldSpace != GoalNode.bWorldSpace || apNode->QNodeData().pInteriorCell != GoalNode.pInteriorCell
        || apNode->QNodeData().pWorldSpace != GoalNode.pWorldSpace)
        return false;
    return true;
}
