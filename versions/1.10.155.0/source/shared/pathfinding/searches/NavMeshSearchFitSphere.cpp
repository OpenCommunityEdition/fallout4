#include "bspathfinding/bsnavmesh.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/navmeshsearchfitsphere.h"

NavMeshSearchFitSphere::NavMeshSearchFitSphere() : SearchCenter(NiPoint3::ZERO), fSearchRadius(0.0f), fSphereRadius(0.0f),
    pAvoidNodeArray(0), bAllowWaterTriangles(true), ucActorTraversalFlags(3) {
}

NavMeshSearchFitSphere::~NavMeshSearchFitSphere() {}

namespace {

unsigned int MakeUniqueID(const BSNavmesh *apNavmesh, unsigned short ausTriangle) {
    return apNavmesh->QNavmeshID() << 16 | ausTriangle;
}

}  // namespace
