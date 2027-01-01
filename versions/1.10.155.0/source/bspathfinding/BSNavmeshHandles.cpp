#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

int BSsprintf(char *, unsigned __int64, const char *, ...);

void BSNavmeshVertHandle::Print(char *apBuffer, unsigned int aiSize) const {
    BSsprintf(apBuffer, aiSize, "(Nav 0x%08x, Vert %u)", pNavMeshInfo ? pNavMeshInfo->NavMeshID : 0, usVertex);
}

void BSNavmeshTriHandle::Print(char *apBuffer, unsigned int aiSize) const {
    BSsprintf(apBuffer, aiSize, "(Nav 0x%08x, Tri %u)", pNavMeshInfo ? pNavMeshInfo->NavMeshID : 0, usTriangle);
}

void BSNavmeshEdgeHandle::Print(char *apBuffer, unsigned int aiSize) const {
    BSsprintf(apBuffer, aiSize, "(Nav 0x%08x, Tri %u, Edge %d)", pNavMeshInfo ? pNavMeshInfo->NavMeshID : 0, usTriangle, iEdgeIndex);
}

void BSNavmeshTriLocation::Print(char *apBuffer, unsigned int aiSize) const {
    BSsprintf(apBuffer, aiSize, "(Nav 0x%08x, Tri %u, (%g, %g, %g)", pNavMeshInfo ? pNavMeshInfo->NavMeshID : 0, usTriangle, Location.x,
        Location.y, Location.z);
}

void BSNavmeshEdgeLocation::Print(char *apBuffer, unsigned int aiSize) const {
    BSsprintf(apBuffer, aiSize, "(Nav 0x%08x, Tri %u, Edge %d, (%g, %g, %g))", pNavMeshInfo ? pNavMeshInfo->NavMeshID : 0, usTriangle,
        iEdgeIndex, Location.x, Location.y, Location.z);
}

BSNavmeshVertHandle::BSNavmeshVertHandle(const BSFastNavmeshVertHandle &aFastVertHandle) {
    pNavMeshInfo = aFastVertHandle.pNavMesh->QNavmeshInfo();
    usVertex = aFastVertHandle.usVertex;
}

BSNavmeshTriHandle::BSNavmeshTriHandle(const BSFastNavmeshTriHandle &aTriHandle) {
    pNavMeshInfo = aTriHandle.pNavMesh->QNavmeshInfo();
    usTriangle = aTriHandle.usTriangle;
}

BSNavmeshEdgeHandle::BSNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &aNavMeshEdgeHandle) {
    pNavMeshInfo = aNavMeshEdgeHandle.pNavMesh->QNavmeshInfo();
    usTriangle = aNavMeshEdgeHandle.usTriangle;
    iEdgeIndex = aNavMeshEdgeHandle.iEdgeIndex;
}

BSNavmeshTriLocation::BSNavmeshTriLocation(const BSFastNavmeshTriLocation &aTriHandle) {
    pNavMeshInfo = aTriHandle.pNavMesh->QNavmeshInfo();
    usTriangle = aTriHandle.usTriangle;
    Location = aTriHandle.Location;
}

BSNavmeshEdgeLocation::BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation &aTriHandle) {
    pNavMeshInfo = aTriHandle.pNavMesh->QNavmeshInfo();
    usTriangle = aTriHandle.usTriangle;
    iEdgeIndex = aTriHandle.iEdgeIndex;
    Location = aTriHandle.Location;
}
