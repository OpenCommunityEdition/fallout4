#include "bscore/win32/bsstring_win32.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSNavmeshInfo::BSNavmeshInfo() : NavMeshID(0), ApproxLocation(NiPoint3::ZERO), pConnectedDoorsA(0), pAdjacentMeshesA(0),
                             usConnectedDoorCount(0), usAdjacentMeshCount(0), fPreferredPercent(0.0f), pNavMesh(0), pBounds(0),
                             usPreferredStartIndex(0), uiFlags(0) {}

bool BSNavmeshInfo::GetNavMesh(BSNavmesh *&aReturnNavMeshPtr) const {
    aReturnNavMeshPtr = pNavMesh;
    return pNavMesh != 0;
}

void BSNavmeshInfo::SetNavMesh(BSNavmesh *apNavMesh) {
    pNavMesh = apNavMesh;
}

void BSNavmeshInfo::FixupNumericIDs(BSPathingNumericIDVisitor &arVisitor) {
    arVisitor.FixupNumericID(NavMeshID);
    unsigned short usAdjacentMeshCount2 = usAdjacentMeshCount;
    unsigned int *pAdjacentMeshesA2 = pAdjacentMeshesA;
    for (unsigned int i = 0; i < usAdjacentMeshCount2; ++i)
        arVisitor.FixupNumericID(pAdjacentMeshesA2[i]);
    unsigned short usConnectedDoorCount2 = usConnectedDoorCount;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> *pConnectedDoorsA2 = pConnectedDoorsA;
    for (unsigned int j = 0; j < usConnectedDoorCount2; ++j)
        pConnectedDoorsA2[j]->FixupNumericID(arVisitor);
    spCell->FixupNumericID(arVisitor);
}

void BSNavmeshInfo::PrintDebugText(char *apBuffer, unsigned int auiMaxSize) const {
    char cellNameBuffer[260];
    BSsprintf(cellNameBuffer, 260, "<Unknown Cell>");
    BSsprintf(apBuffer, auiMaxSize, "0x%08x (%s)", NavMeshID, cellNameBuffer);
}
