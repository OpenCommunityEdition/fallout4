#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/obstacle/navmeshobstacletask.h"

void ObstacleTaskNavMeshOperation::PrintDebugText(DEBUGTEXT_LOCATION aLoc, IDebugText *apText) {
    const char *format;
    switch (eType) {
    case OBSTACLE_TASK_TYPE_ADD_OBSTACLE:
        format = "\tAdd Obstacle %08x";
        break;
    case OBSTACLE_TASK_TYPE_ADD_OBSTACLE_FOR_UPDATE:
        format = "\tAdd Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE:
        format = "\tRemove Obstacle %08x";
        break;
    case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE_FOR_UPDATE:
        format = "\tRemove Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_TYPE_ADD_DOOR:
        format = "\tAdd Door %08x";
        break;
    case OBSTACLE_TASK_TYPE_REMOVE_DOOR:
        format = "\tRemove Door %08x";
        break;
    default:
        return;
    }
    apText->PrintLine(aLoc, DTJ_LEFT, format, spObstacle->SourceFormID);
}

ObstacleTaskData::~ObstacleTaskData() {}
