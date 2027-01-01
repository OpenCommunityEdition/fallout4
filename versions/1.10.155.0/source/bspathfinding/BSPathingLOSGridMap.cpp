#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bspathfinding/bspathinglosmap.h"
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

bool BSPathingLOSGridCell::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &aspLOSMap) {
    char *pdestArray = aspLOSMap->GetArrayForNavMesh(pNavMeshInfo->GetNavMeshID());
    if (!pdestArray)
        return false;
    BSTSmartPointer<BSNavmesh> spmesh;
    if (!pNavMeshInfo->GetNavMesh(spmesh))
        return false;
    const BSTArray<unsigned short> *ptriangles = spmesh->GetTrianglesForGridCell(iNavMeshGridCellIndex);
    if (!ptriangles)
        return false;
    if (SeenTriangleList.QSize()) {
        unsigned int iminSize = BSMIN(SeenTriangleList.QSize(), ptriangles->QSize());
        for (unsigned int i = 0; i < iminSize; ++i)
            pdestArray[(*const_cast<BSTArray<unsigned short> *>(ptriangles))[i]] = SeenTriangleList[i];
    } else if (bAllSeen) {
        for (unsigned int index = 0; index < ptriangles->QSize(); ++index)
            pdestArray[(*const_cast<BSTArray<unsigned short> *>(ptriangles))[index]] = 3;
    } else {
        for (unsigned int uiValue = 0; uiValue < ptriangles->QSize(); ++uiValue) {
            unsigned short triangle = (*const_cast<BSTArray<unsigned short> *>(ptriangles))[uiValue];
            if (pdestArray[triangle] == 127)
                pdestArray[triangle] = '\0';
        }
    }
    return true;
}

bool BSPathingLOSGridCell::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap> &aspLOSMap) {
    char *psrcArray = aspLOSMap->GetArrayForNavMesh(pNavMeshInfo->GetNavMeshID());
    if (!psrcArray)
        return false;
    bool b;
    BSTSmartPointer<BSNavmesh> spmesh;
    const BSTArray<unsigned short> *ptriangles;
    if (pNavMeshInfo->GetNavMesh(spmesh) && (ptriangles = spmesh->GetTrianglesForGridCell(iNavMeshGridCellIndex))) {
        SeenTriangleList.Clear();
        SeenTriangleList.SetSize(ptriangles->QSize());
        bAllSeen = true;
        for (unsigned int i = 0; i < ptriangles->QSize(); ++i) {
            (&SeenTriangleList.GetFirst())[i] = psrcArray[(&ptriangles->GetFirst())[i]];
            if (static_cast<unsigned char>((&SeenTriangleList.GetFirst())[i] - 1) > 125)
                bAllSeen = false;
        }
        if (bAllSeen)
            SeenTriangleList.Clear(true);
        b = true;
    } else {
        b = false;
    }
    return b;
}

bool BSPathingLOSGridCell::SetLocationSeen(const BSPathingLocation &arLocation, bool abSeen) {
    BSTSmartPointer<BSNavmesh> spmesh;
    if (!pNavMeshInfo->GetNavMesh(spmesh))
        return false;
    const BSTArray<unsigned short> *ptriangles = spmesh->GetTrianglesForGridCell(iNavMeshGridCellIndex);
    if (bAllSeen) {
        if (abSeen)
            return true;
        bAllSeen = false;
        SeenTriangleList.SetSize(ptriangles->QSize());
        for (unsigned int i = 0; i < ptriangles->QSize(); ++i) {
            if ((&ptriangles->GetFirst())[i] == arLocation.GetTriangle())
                (&SeenTriangleList.GetFirst())[i] = -1;
            else
                (&SeenTriangleList.GetFirst())[i] = 1;
        }
        return true;
    }
    if (ptriangles->QSize() != SeenTriangleList.QSize())
        return false;
    for (unsigned int j = 0; j < ptriangles->QSize(); ++j) {
        if ((&ptriangles->GetFirst())[j] == arLocation.GetTriangle()) {
            (&SeenTriangleList.GetFirst())[j] = abSeen ? 1 : -1;
            return true;
        }
    }
    return false;
}

void BSPathingLOSGrid::Setup(BSNavmeshInfo *apNavMeshInfo) {
    pNavMeshInfo = apNavMeshInfo;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spTSmartPointer(0);
    if (!apNavMeshInfo->GetNavMesh(spTSmartPointer))
        pNavMeshInfo = 0;
    else
        Setup(spTSmartPointer);
}

bool BSPathingLOSGrid::SetLocationSeen(const BSPathingLocation &arLocation, bool abSeen) {
    BSTSmartPointer<BSNavmesh> spmesh;
    bool bresult = false;
    if (arLocation.GetNavMesh(spmesh)) {
        BSScrapArray<unsigned int> gridCells;
        spmesh->GetGridIndicesForTriangle(arLocation.GetTriangle(), gridCells);
        unsigned int uinumLOScells = LOSGridCells.QSize();
        unsigned int uinumgridcells = 0;
        for (unsigned int i = gridCells.QSize(); uinumgridcells < i; ++uinumgridcells) {
            unsigned int iindex = (&gridCells.GetFirst())[uinumgridcells];
            if (iindex < uinumLOScells) {
                if ((&LOSGridCells.GetFirst())[iindex]->SetLocationSeen(arLocation, abSeen))
                    bresult = true;
            }
        }
    }
    return bresult;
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
