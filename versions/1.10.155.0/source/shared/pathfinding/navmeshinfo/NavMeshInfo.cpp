#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfo.h"

NavMeshInfo::NavMeshInfo() {}

NavMeshInfo::~NavMeshInfo() {
    if (pNavMesh)
        pNavMesh->ClearNavmeshInfo();
}

void NavMeshInfo::SetNavMesh(NavMesh *apNavMesh) {
    if (apNavMesh)
        pNavMesh = apNavMesh;
    else
        pNavMesh = 0;
}

void NavMeshInfo::SetAltered(bool abAltered) {}
