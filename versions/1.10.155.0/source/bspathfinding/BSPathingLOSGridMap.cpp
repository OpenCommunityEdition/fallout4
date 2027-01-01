#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bssystem/bstsmartpointer.h"

void BSPathingLOSGridCell::Setup(BSNavmeshInfo *apNavMeshInfo, unsigned int aiGridIndex) {
    bAllSeen = false;
    pNavMeshInfo = apNavMeshInfo;
    iNavMeshGridCellIndex = aiGridIndex;
}

void BSPathingLOSGridCell::CopyTo(BSPathingLOSGridCell &arCopy) const {
    SeenTriangleList.CopyTo(arCopy.SeenTriangleList);
    arCopy.bAllSeen = bAllSeen;
    arCopy.pNavMeshInfo = pNavMeshInfo;
    arCopy.iNavMeshGridCellIndex = iNavMeshGridCellIndex;
}

void BSPathingLOSGrid::Setup(BSNavmeshInfo *apNavMeshInfo) {
    pNavMeshInfo = apNavMeshInfo;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spTSmartPointer(0);
    if (!apNavMeshInfo->GetNavMesh(spTSmartPointer))
        pNavMeshInfo = 0;
    else
        Setup(spTSmartPointer);
}

BSPathingLOSGridMap::BSPathingLOSGridMap() : fPercentSeen(0.0f), fRadius(0.0f), fSightRadius(0.0f), iRefCount(0) {}

BSPathingLOSGridMap::~BSPathingLOSGridMap() {
    Clear();
}

void BSPathingLOSGridMap::ClearSeen() {
    fPercentSeen = 0.0f;
    Clear();
    Initialize(Center, fRadius);
}
