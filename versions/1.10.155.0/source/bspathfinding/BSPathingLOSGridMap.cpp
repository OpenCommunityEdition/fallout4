#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglosgridmap.h"

void BSPathingLOSGridCell::Setup(BSNavmeshInfo *apNavMeshInfo, unsigned int aiGridIndex) {
    bAllSeen = false;
    pNavMeshInfo = apNavMeshInfo;
    iNavMeshGridCellIndex = aiGridIndex;
}
