#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/navmeshsearchclosepoint.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

NavMeshSearchClosePoint::NavMeshSearchClosePoint() : pFilters(0) {
}

NavMeshSearchClosePoint::~NavMeshSearchClosePoint() {}
