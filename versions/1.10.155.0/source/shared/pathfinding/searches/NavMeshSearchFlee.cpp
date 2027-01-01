#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/navmeshsearchflee.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

NavMeshSearchFlee::NavMeshSearchFlee() : bFavorGoingTowardsGoal(false) {
}

NavMeshSearchFlee::~NavMeshSearchFlee() {}
