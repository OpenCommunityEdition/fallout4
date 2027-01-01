#include "bspathfinding/bsnavmesh.h"
#include "shared/pathfinding/searches/navmeshsearchfitsphere.h"

NavMeshSearchFitSphere::~NavMeshSearchFitSphere() {}

namespace {

unsigned int MakeUniqueID(const BSNavmesh *apNavmesh, unsigned short ausTriangle) {
    return apNavmesh->QNavmeshID() << 16 | ausTriangle;
}

}  // namespace
