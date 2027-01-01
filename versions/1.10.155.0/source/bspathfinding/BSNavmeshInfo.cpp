#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bssystem/bstsmartpointer.h"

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
