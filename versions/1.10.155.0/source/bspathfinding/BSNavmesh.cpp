#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bsnavmeshgrid.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bsnavmeshportal.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

void UnpackPortalEdgeHashID(unsigned int aHashID, unsigned short &arOUTTriIndex, int &arOUTEdgeIndex) {
    arOUTTriIndex = aHashID >> 2;
    arOUTEdgeIndex = aHashID & 3;
}

}  // namespace

BSNavmeshInfo *BSNavmesh::QNavmeshInfo() const {
    return pNavmeshInfo;
}

const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &BSNavmesh::QParentCell() const {
    return spParentCell;
}

bool BSNavmesh::GetMatchingEdge(const BSFastNavmeshEdgeHandle &aThisEdge, BSFastNavmeshEdgeHandle &aRetOtherEdge) {
    return aThisEdge.pNavMesh->GetMatchingEdge(aThisEdge.usTriangle, aThisEdge.iEdgeIndex, aRetOtherEdge.pNavMesh,
        aRetOtherEdge.usTriangle, aRetOtherEdge.iEdgeIndex);
}

BSNavmeshTriangleDoorPortal *BSNavmesh::GetDoorPortalFromArray(unsigned short aiDoorPortalIndex) {
    return &DoorPortals[aiDoorPortalIndex];
}

const BSNavmeshTriangleDoorPortal *BSNavmesh::GetDoorPortalFromArray(unsigned short aiDoorPortalIndex) const {
    return &DoorPortals[aiDoorPortalIndex];
}

unsigned short BSNavmesh::AddVertex(const BSNavmeshVertex &aVertex) {
    AutoMemContext memContext(MC_NM_DATA, true, __FILE__, __LINE__);
    return static_cast<unsigned short>(Vertices.Add(aVertex));
}

unsigned short BSNavmesh::AddTriangle(const BSNavmeshTriangle &aTriangle) {
    AutoMemContext memContext(MC_NM_DATA, true, __FILE__, __LINE__);
    return static_cast<unsigned short>(Triangles.Add(aTriangle));
}

unsigned short BSNavmesh::AddExtraEdgeInfo(const BSNavmeshEdgeExtraInfo &aExtraInfo) {
    AutoMemContext memContext(MC_NM_DATA, true, __FILE__, __LINE__);
    return static_cast<unsigned short>(ExtraEdgeInfo.Add(aExtraInfo));
}

unsigned int BSNavmesh::AddDoorPortal(const BSNavmeshTriangleDoorPortal &aDoorPortal) {
    AutoMemContext memContext(MC_NM_DATA, true, __FILE__, __LINE__);
    return DoorPortals.Add(aDoorPortal);
}

const BSNavmeshCoverEdge &BSNavmesh::QCoverEdge(unsigned short ausCoverEdgeIndex) const {
    return CoverArray[ausCoverEdgeIndex];
}

bool BSNavmesh::IsCoverEdgeDynamic(unsigned short ausCoverEdgeIndex) const {
    bool bResult = false;
    if (Obstacles.QSize() != 0 && Obstacles[0]->iFirstAddedCoverEdgeIndex <= ausCoverEdgeIndex)
        bResult = true;
    return bResult;
}

unsigned int BSNavmesh::GetGridCellCount() const {
    return MeshGrid.GetGridSize() * MeshGrid.GetGridSize();
}

unsigned int BSNavmesh::GetGridIndex(const NiPoint3 &arLoc) const {
    return MeshGrid.GetGridIndex(arLoc);
}

bool BSNavmesh::AddTriangleToGrid(unsigned short ausTriangleIndex) {
    return AddTrianglesToGrid(ausTriangleIndex, ausTriangleIndex);
}

bool BSNavmesh::RemoveTriangleFromGrid(unsigned short ausTriangleIndex) {
    return RemoveTrianglesFromGrid(ausTriangleIndex, ausTriangleIndex);
}

unsigned short BSNavmesh::FindTriangleForLocation(const NiPoint3 &arLocation, FindTriangleForLocationFilter &arFilter) const {
    float fValue;
    return FindTriangleForLocation(arLocation, arFilter, fValue);
}

bool BSNavmesh::IsPointInsideNavmesh(const NiPoint3 &arPoint, FindTriangleForLocationFilter &arFilter) {
    float fValue;
    return FindTriangleForLocation(arPoint, arFilter, fValue) != 0xFFFF;
}

unsigned int BSNavmesh::GetUndoDataIndexForObstacle(const NiPointer<BSNavmeshObstacleData> &aBox) {
    for (unsigned int i = 0; i < Obstacles.QSize(); ++i) {
        if (Obstacles[i]->spObstacle == aBox)
            return i;
    }
    return 0xFFFFFFFF;
}

void BSNavmesh::GetTrianglesForAABB(const NiPoint3 &arLocStart, const NiPoint3 &arLocEnd,
                                    BSTArray<unsigned short, BSTArrayHeapAllocator> &arReturnArray) const {
    MeshGrid.GetTriangleDataForAABB(arLocStart, arLocEnd, arReturnArray);
}

void BSNavmesh::GetTrianglesForAABB(const NiPoint3 &arLocStart, const NiPoint3 &arLocEnd,
                                    BSScrapArray<unsigned short> &arReturnArray) const {
    MeshGrid.GetTriangleDataForAABB(arLocStart, arLocEnd, arReturnArray);
}

void BSNavmesh::DisablePortal(unsigned short aTriangleIndex, int aEdgeIndex) {
    SetPortalSwap(aTriangleIndex, aEdgeIndex, 0xFFFF, 0);
}
