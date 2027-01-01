#include "bscore/bstsmallarray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/movementnavmeshboundsmanager.h"
#include "bssystem/bstsmartpointer.h"

namespace VelocityObstacle { namespace Utilities { bool BuildVOsFromNavmeshEdges(BSPathingLocation &, float, float, BSTSmallArray<ObstaclePolygon, 4> &); } }

namespace {

SettingT<INISettingCollection> iMaxObstacleBuildPerFrame("iMaxObstacleBuildPerFrame:Pathfinding", 1);

}  // namespace

MovementNavmeshBoundsManager::MovementNavmeshBoundsManager() {
}

MovementNavmeshBoundsManager::~MovementNavmeshBoundsManager() {}

bool MovementNavmeshBoundsManager::BuildVOsFromNavmeshEdges(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,
                                                            BSTSmartPointerIntrusiveRefCount> &aspObstacleQuery) {
    return VelocityObstacle::Utilities::BuildVOsFromNavmeshEdges(aspObstacleQuery->Location, aspObstacleQuery->fDistance,
        aspObstacleQuery->fOffset, aspObstacleQuery->Polygons);
}
